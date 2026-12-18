#!/usr/bin/env python3
"""Select the foundation CI tests for one push: the smoke selection plus targeted tests.

Two steps surround the build, so that the job builds only the executables it runs:

  plan    Before the build. Reads the smoke selection and the targeted map, finds the
          changed paths of the push, and writes the plan: the test executables the
          job builds, the smoke entries, and the targeted entries each changed path selects.
  expand  After the build. Lists the tests each entry selects in the built executables,
          writes the exact gtest filter the known-failure gate runs, and the job report.

  check   Verifies that the targeted map covers every tracked source, include, test and
          build file, so that an unmapped file is a decision and not an oversight.
  labels  After the build. Verifies the role labels of the built tests (cmake/test-roles.txt):
          each gtest has exactly one role, none is unclassified, no test name is duplicated,
          every PR-tier role selects at least one test (ctest -N -L), and each smoke entry
          carries intent-smoke, oracle-mutation or fuzz-replay.

Inputs (tracked, one entry per line, '#' starts the rationale):
  .github/ci/smoke-selection.txt   <executable> <gtest name>            # rationale
  .github/ci/targeted-map.txt      <path glob> <executable|-> <gtest filter>  # reason

A path glob uses '**' for any path, '*' for anything within one directory level and
'?' for one character. An executable '-' means the path is mapped to no test
selection, and the reason must say why.

A path outside the map adds nothing to the smoke selection; the report names it.
Targeted tests are the union of every matched entry. A targeted entry that matches no
test in the built executables fails the job, so the map cannot silently drift.
"""

import argparse
import json
import os
import re
import subprocess
import sys

import pr_gate

SMOKE_FILE = ".github/ci/smoke-selection.txt"
MAP_FILE = ".github/ci/targeted-map.txt"
ZERO_SHA = "0" * 40


class SelectionError(Exception):
    pass


def parse_entries(path, arity):
    """Return [(tokens, rationale, line_number)] for each entry line of a selection file."""
    entries = []
    with open(path, encoding="utf-8") as handle:
        for number, raw in enumerate(handle, 1):
            line = raw.strip()
            if not line or line.startswith("#"):
                continue
            body, _, rationale = line.partition(" #")
            tokens = body.split()
            if len(tokens) != arity:
                raise SelectionError(f"{path}:{number}: expected {arity} fields, found {len(tokens)}")
            if not rationale.strip():
                raise SelectionError(f"{path}:{number}: every entry needs a rationale after '#'")
            entries.append((tokens, rationale.strip(), number))
    return entries


def glob_regex(glob):
    out, i = [], 0
    while i < len(glob):
        if glob.startswith("**/", i):
            out.append("(?:.*/)?")
            i += 3
        elif glob.startswith("**", i):
            out.append(".*")
            i += 2
        elif glob[i] == "*":
            out.append("[^/]*")
            i += 1
        elif glob[i] == "?":
            out.append("[^/]")
            i += 1
        else:
            out.append(re.escape(glob[i]))
            i += 1
    return re.compile("".join(out) + r"\Z")


def git(*args):
    return subprocess.run(["git", *args], check=True, capture_output=True, text=True).stdout


def changed_paths(base, head):
    """Paths changed between base and head. A zero or unknown base diffs head against its parent."""
    if base and base != ZERO_SHA:
        try:
            merge_base = git("merge-base", base, head).strip()
            return git("diff", "--name-only", "--no-renames", merge_base, head).split(), f"diff against {merge_base[:12]}"
        except subprocess.CalledProcessError:
            pass
    return git("diff", "--name-only", "--no-renames", f"{head}~1", head).split(), "new branch or unknown base: diff against the parent of the head"


def read_targets(path, smoke):
    """Executables a platform builds, from a whitespace list with '#' comments. Each needs a smoke entry."""
    with open(path, encoding="utf-8") as handle:
        names = [token for line in handle for token in line.split("#", 1)[0].split()]
    smoke_exes = {tokens[0] for tokens, _, _ in smoke}
    missing = sorted(set(names) - smoke_exes)
    if missing:
        raise SelectionError(f"{path}: target without a smoke entry: {', '.join(missing)}")
    return sorted(set(names))


def plan(args):
    smoke = parse_entries(os.path.join(args.root, SMOKE_FILE), 2)
    mapping = parse_entries(os.path.join(args.root, MAP_FILE), 3)
    targets = read_targets(args.targets, smoke) if args.targets else None
    if args.paths:
        with open(args.paths, encoding="utf-8") as handle:
            paths, base_note = [line.strip() for line in handle if line.strip()], "paths from file"
    else:
        paths, base_note = changed_paths(args.base, args.head)
    targeted = {}
    unmapped, no_test = [], []
    skipped = []
    for path in paths:
        matches = [(tokens, reason) for tokens, reason, _ in mapping if glob_regex(tokens[0]).match(path)]
        if not matches:
            unmapped.append(path)
        for tokens, reason in matches:
            if tokens[1] == "-":
                no_test.append({"path": path, "glob": tokens[0], "reason": reason})
                continue
            key = (tokens[1], tokens[2])
            entry = targeted.setdefault(key, {"executable": tokens[1], "filter": tokens[2], "reasons": [], "paths": []})
            if f"{tokens[0]}: {reason}" not in entry["reasons"]:
                entry["reasons"].append(f"{tokens[0]}: {reason}")
            if path not in entry["paths"]:
                entry["paths"].append(path)
    if targets is None:
        executables = sorted({tokens[0] for tokens, _, _ in smoke} | {entry["executable"] for entry in targeted.values()})
    else:
        executables = targets
        for tokens, rationale, _ in smoke:
            if tokens[0] not in targets:
                skipped.append({"kind": "smoke", "executable": tokens[0], "test": tokens[1]})
        smoke = [entry for entry in smoke if entry[0][0] in targets]
        for key in [key for key, entry in targeted.items() if entry["executable"] not in targets]:
            entry = targeted.pop(key)
            skipped.append({"kind": "targeted", "executable": entry["executable"], "filter": entry["filter"],
                            "reasons": entry["reasons"], "paths": entry["paths"]})
    out = {
        "base_note": base_note,
        "changed": paths,
        "unmapped": unmapped,
        "no_test": no_test,
        "smoke": [{"executable": tokens[0], "test": tokens[1], "rationale": rationale} for tokens, rationale, _ in smoke],
        "targeted": list(targeted.values()),
        "skipped": skipped,
        "executables": executables,
    }
    os.makedirs(args.out, exist_ok=True)
    with open(os.path.join(args.out, "plan.json"), "w", encoding="utf-8") as handle:
        json.dump(out, handle, indent=2)
    with open(os.path.join(args.out, "executables.txt"), "w", encoding="utf-8") as handle:
        handle.write(" ".join(executables) + "\n")
    print(f"Changed paths: {len(paths)} ({base_note})")
    print(f"Targeted entries selected: {len(targeted)}; executables to build: {' '.join(executables)}")
    if skipped:
        print(f"Not run on this platform (executable not built): {len(skipped)} entries")
    if unmapped:
        print("Changed paths outside the map (smoke selection only): " + ", ".join(unmapped))
    return 0


def expand(args):
    with open(os.path.join(args.out, "plan.json"), encoding="utf-8") as handle:
        plan_data = json.load(handle)
    executables, unbuilt = pr_gate.gtest_executables(args.build_dir)
    paths = {pr_gate.executable_name(exe): exe for exe in executables}
    selected, order, problems = {}, [], []

    def add(name, executable, reason):
        if name not in selected:
            selected[name] = {"executable": executable, "reasons": []}
            order.append(name)
        selected[name]["reasons"].append(reason)

    for entry in plan_data["smoke"]:
        exe = entry["executable"]
        if exe not in paths:
            problems.append(f"SMOKE EXECUTABLE NOT BUILT: {exe}")
            continue
        names = pr_gate.list_tests(paths[exe], args.build_dir, entry["test"], args.timeout)
        if names != [entry["test"]]:
            problems.append(f"SMOKE TEST NOT FOUND in {exe}: {entry['test']}")
            continue
        add(entry["test"], exe, f"smoke: {entry['rationale']}")
    for entry in plan_data["targeted"]:
        exe = entry["executable"]
        if exe not in paths:
            problems.append(f"TARGETED EXECUTABLE NOT BUILT: {exe} (map entry {entry['filter']})")
            continue
        names = pr_gate.list_tests(paths[exe], args.build_dir, entry["filter"], args.timeout)
        if not names:
            problems.append(f"MAP ENTRY MATCHES NO TEST in {exe}: {entry['filter']}")
            continue
        for name in names:
            add(name, exe, f"targeted: {'; '.join(entry['reasons'])} (changed: {', '.join(entry['paths'])})")

    filter_text = ":".join(order)
    with open(os.path.join(args.out, "selected-filter.txt"), "w", encoding="utf-8") as handle:
        handle.write(filter_text + "\n")
    lines = [
        "## Foundation test selection",
        "",
        f"Diff: {plan_data['base_note']}. Changed paths: {len(plan_data['changed'])}.",
        f"Smoke selection: {len(plan_data['smoke'])} tests. Targeted entries: {len(plan_data['targeted'])}. "
        f"Tests selected in total: {len(order)}.",
        "",
    ]
    if plan_data["unmapped"]:
        lines += [
            "Changed paths outside the map run the smoke selection only: "
            + ", ".join(f"`{p}`" for p in plan_data["unmapped"]),
            "",
        ]
    if plan_data["no_test"]:
        lines += ["Changed paths mapped to no test: "
                  + ", ".join(f"`{e['path']}` ({e['reason']})" for e in plan_data["no_test"]), ""]
    if not plan_data["targeted"]:
        lines += ["No changed path selected a targeted test. The smoke selection is the whole selection.", ""]
    for item in plan_data.get("skipped", []):
        if item["kind"] == "smoke":
            lines += [f"Smoke test not run on this platform (executable not built): `{item['test']}` in {item['executable']}", ""]
        else:
            lines += [f"Targeted entry not run on this platform (executable not built): {item['executable']} "
                      f"`{item['filter']}` for {', '.join(f'`{p}`' for p in item['paths'])}", ""]
    lines += ["| Test | Executable | Selected because |", "| --- | --- | --- |"]
    for name in order:
        info = selected[name]
        lines.append(f"| `{name}` | {info['executable']} | {' / '.join(info['reasons'])} |")
    lines.append("")
    report = "\n".join(lines) + "\n"
    with open(os.path.join(args.out, "selection-report.md"), "w", encoding="utf-8") as handle:
        handle.write(report)
    print(f"Selected tests: {len(order)}")
    for problem in problems:
        print(problem)
    if args.summary:
        with open(args.summary, "a", encoding="utf-8") as handle:
            handle.write(report)
    return 1 if problems else 0


ROLES = ("intent-smoke", "contract-required", "oracle-mutation", "metamorphic", "fuzz-replay",
         "quality-benchmark", "corpus-nightly", "historical-diagnostic")
PR_ROLES = ("intent-smoke", "contract-required", "oracle-mutation", "metamorphic", "fuzz-replay")
SMOKE_ROLES = ("intent-smoke", "oracle-mutation", "fuzz-replay")
UNCLASSIFIED = "unclassified"


def role_count(build_dir, label):
    out = subprocess.run(["ctest", "--test-dir", build_dir, "-N", "-L", f"^{label}$"],
                         capture_output=True, text=True, check=True).stdout
    match = re.search(r"Total Tests: (\d+)", out)
    if not match:
        raise SelectionError(f"ctest -N -L ^{label}$ printed no total")
    return int(match.group(1))


def labels(args):
    listing = subprocess.run(["ctest", "--test-dir", args.build_dir, "--show-only=json-v1"],
                             capture_output=True, text=True, check=True).stdout
    tests = json.loads(listing)["tests"]
    problems, seen, gtests = [], {}, {}
    for test in tests:
        seen[test["name"]] = seen.get(test["name"], 0) + 1
        found = [p["value"] for p in test.get("properties", []) if p["name"] == "LABELS"]
        test_labels = found[0] if found else []
        command = test.get("command")
        if command is None:
            problems.append(f"NOT BUILT: {test['name']} has no command")
            continue
        gtest_args = [arg for arg in command if arg.startswith("--gtest_filter=")]
        if not gtest_args:
            continue  # configure and version checks: tier contents without a role label
        gtest_name = gtest_args[0][len("--gtest_filter="):]
        gtests[(os.path.basename(command[0]), gtest_name)] = test_labels
        if UNCLASSIFIED in test_labels:
            problems.append(f"UNCLASSIFIED: {test['name']}: add a row to cmake/test-roles.txt")
        elif len(test_labels) != 1 or test_labels[0] not in ROLES:
            problems.append(f"NOT ONE ROLE: {test['name']} has labels {test_labels}")
    for name, count in seen.items():
        if count > 1:
            problems.append(f"DUPLICATE: {name} is registered {count} times (rows overlap)")
    smoke = parse_entries(os.path.join(args.root, SMOKE_FILE), 2)
    for tokens, _, _ in smoke:
        test_labels = gtests.get((tokens[0], tokens[1]))
        if test_labels is None:
            problems.append(f"SMOKE TEST NOT REGISTERED: {tokens[1]} in {tokens[0]}")
        elif not set(test_labels) & set(SMOKE_ROLES):
            problems.append(f"SMOKE TEST WITHOUT A SMOKE ROLE: {tokens[1]} has labels {test_labels}")
    counts = {label: role_count(args.build_dir, label) for label in ROLES + (UNCLASSIFIED,)}
    for label in PR_ROLES:
        if counts[label] == 0:
            problems.append(f"EMPTY PR-TIER ROLE: {label} selects no test")
    if counts[UNCLASSIFIED]:
        problems.append(f"UNCLASSIFIED TESTS: {counts[UNCLASSIFIED]}")
    lines = ["## Test role labels", "", "| Label | Tests selected by `ctest -N -L` |", "| --- | --- |"]
    lines += [f"| `{label}` | {counts[label]} |" for label in ROLES + (UNCLASSIFIED,)]
    lines += ["", f"Gtest entries: {len(gtests)}. Problems: {len(problems)}.", ""]
    for problem in problems:
        lines.append(f"- {problem}")
    report = "\n".join(lines) + "\n"
    print(report)
    if args.summary:
        with open(args.summary, "a", encoding="utf-8") as handle:
            handle.write(report)
    return 1 if problems else 0


def check(args):
    mapping = parse_entries(os.path.join(args.root, MAP_FILE), 3)
    regexes = [glob_regex(tokens[0]) for tokens, _, _ in mapping]
    tracked = git("ls-files").split()
    covered = [p for p in tracked if p.startswith(("src/", "include/", "tests/", "cmake/")) or p == "CMakeLists.txt"]
    uncovered = [p for p in covered if not any(r.match(p) for r in regexes)]
    for path in uncovered:
        print(f"UNMAPPED: {path} has no entry in {MAP_FILE}")
    return 1 if uncovered else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--root", default=os.getcwd(), help="repository root")
    sub = parser.add_subparsers(dest="command", required=True)

    p = sub.add_parser("plan")
    p.add_argument("--base", help="commit before the push (github.event.before)")
    p.add_argument("--head", default="HEAD")
    p.add_argument("--paths", help="file of changed paths, instead of git diff (for local checks)")
    p.add_argument("--targets", help="executables this platform builds; smaller than the full selection")
    p.add_argument("--out", required=True)
    p.set_defaults(run=plan)

    e = sub.add_parser("expand")
    e.add_argument("--out", required=True, help="directory written by plan")
    e.add_argument("--build-dir", required=True)
    e.add_argument("--timeout", type=int, default=300, help="seconds to list one executable's tests")
    e.add_argument("--summary", default=os.environ.get("GITHUB_STEP_SUMMARY"))
    e.set_defaults(run=expand)

    c = sub.add_parser("check")
    c.set_defaults(run=check)

    lb = sub.add_parser("labels")
    lb.add_argument("--build-dir", required=True, help="configured build with the PR-tier test executables built")
    lb.add_argument("--summary", default=os.environ.get("GITHUB_STEP_SUMMARY"))
    lb.set_defaults(run=labels)

    args = parser.parse_args()
    try:
        return args.run(args)
    except (SelectionError, OSError, subprocess.CalledProcessError) as error:
        print(f"FAIL: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    sys.exit(main())
