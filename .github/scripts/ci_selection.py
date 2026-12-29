#!/usr/bin/env python3
"""Select the foundation CI tests for one push: the smoke selection plus targeted tests.

Two steps surround the build, so that the job builds only the executables it runs:

  plan    Before the build. Reads the smoke selection and the targeted map, finds the
          changed paths of the push, and writes the plan: the test executables the
          job builds, the smoke entries, and the targeted entries each changed path selects.
  expand  After the build. Lists the tests each entry selects in the built executables,
          writes the exact gtest filter the known-failure gate runs, and the job report.
          Under a time budget it keeps smoke first, then the required tests, then the tests
          the push adds, then the tests of changed test files, then the rest; the report names
          the cut tests, and names a cut required test in a warning of its own.

  durations  Rewrites the measured durations file from the gtest reports of the green runs
          that its header names. Each test takes the largest time over those runs.
  check   Verifies that the targeted map covers every tracked source, include, test and
          build file, so that an unmapped file is a decision and not an oversight. It also checks
          that every gtest suite of a mapped test source file is selected by one of that file's
          entries; an entry with '-' is exempt.
  labels  After the build. Verifies the role labels of the built tests (cmake/test-roles.txt):
          each gtest has exactly one role, none is unclassified, no test name is duplicated,
          every PR-tier role selects at least one test (ctest -N -L), and each smoke entry
          carries intent-smoke, oracle-mutation or fuzz-replay.

Inputs (tracked, one entry per line, '#' starts the rationale):
  .github/ci/smoke-selection.txt   <executable> <gtest name>            # rationale
  .github/ci/targeted-map.txt      <path glob> <executable|-> <gtest filter> [required]  # reason

A path glob uses '**' for any path, '*' for anything within one directory level and
'?' for one character. An executable '-' means the path is mapped to no test
selection, and the reason must say why. The optional fourth field 'required' marks an entry
whose tests a push must run when it selects them: they are kept right after the smoke tests,
and a required test that does not fit the budget is named in a warning. Any other fourth
field fails the check, and a '-' entry cannot be required.

A path outside the map adds nothing to the smoke selection; the report names it.
Targeted tests are the union of every matched entry. A targeted entry that matches no
test in the built executables fails the job, so the map cannot silently drift.
"""

import argparse
import glob
import json
import os
import re
import subprocess
import sys
import urllib.parse
import urllib.request
import xml.etree.ElementTree as ET

import pr_gate

SMOKE_FILE = ".github/ci/smoke-selection.txt"
MAP_FILE = ".github/ci/targeted-map.txt"
DURATIONS_FILE = ".github/ci/test-durations.txt"
DURATION_COLUMNS = ("linux", "macos")
UNMEASURED_MARK = "-"  # a durations column with no source run that measured the test
UNMEASURED_SECONDS = 30.0  # estimate for a test with no measured duration; the report names those tests
DURATION_SOURCE = re.compile(r"^# source (linux|macos) (\d+) ([0-9a-f]{40})$")  # header line naming one source run
DURATIONS_HEADER = """# Measured test durations for the foundation test-step budget (ci_selection.py expand).
# One line per gtest name: <Suite.Test> <linux seconds> <macos seconds>. '-' means no source run measured the test on that platform.
# Each value is the largest gtest time of the test over the source runs of that platform. The largest time keeps the budget conservative.
# Source runs are completed green push and workflow_dispatch runs. Cancelled, failed and pull-request runs are not used.
# A test not listed, or with '-' for its platform, is estimated at 30 seconds and named in the selection report.
# Regenerate: for each source line, download its test report with
#   gh run download <run id> -n <platform>-test-report -D <dir>/<platform>/<run id>
# then run `python3 .github/scripts/ci_selection.py durations --dir <dir>`. It rewrites this file from the source lines below.
# Source runs (platform, run id, commit):
"""
ZERO_SHA = "0" * 40
TEST_MACRO = re.compile(r"^\s*TEST(?:_F|_P)?\(\s*(\w+)\s*,\s*(\w+)\s*\)")  # a TEST, TEST_F or TEST_P line
GTEST_DEFINITION = re.compile(r"^\s*(TEST|TEST_F|TEST_P)\(\s*(\w+)\s*,\s*(\w+)\s*\)", re.MULTILINE)  # may wrap over lines
GTEST_INSTANTIATION = re.compile(r"INSTANTIATE_TEST_(?:SUITE|CASE)_P\(\s*(\w*)\s*,\s*(\w+)")  # Prefix, Suite
REQUIRED_MARKER = "required"  # the optional fourth field of a targeted-map entry


class SelectionError(Exception):
    pass


def parse_entries(path, arities):
    """Return [(tokens, rationale, line_number)] for each entry line of a selection file."""
    entries = []
    with open(path, encoding="utf-8") as handle:
        for number, raw in enumerate(handle, 1):
            line = raw.strip()
            if not line or line.startswith("#"):
                continue
            body, _, rationale = line.partition(" #")
            tokens = body.split()
            if len(tokens) not in arities:
                expected = " or ".join(str(arity) for arity in arities)
                raise SelectionError(f"{path}:{number}: expected {expected} fields, found {len(tokens)}")
            if not rationale.strip():
                raise SelectionError(f"{path}:{number}: every entry needs a rationale after '#'")
            entries.append((tokens, rationale.strip(), number))
    return entries


def parse_map(path):
    """Return [(tokens, reason, required)] for each targeted-map entry. tokens are path, executable, filter."""
    entries = []
    for tokens, reason, number in parse_entries(path, (3, 4)):
        required = len(tokens) == 4
        if required and tokens[3] != REQUIRED_MARKER:
            raise SelectionError(f"{path}:{number}: unknown marker '{tokens[3]}'; the only marker is '{REQUIRED_MARKER}'")
        if required and tokens[1] == "-":
            raise SelectionError(f"{path}:{number}: a '-' entry selects no test, so it cannot be '{REQUIRED_MARKER}'")
        entries.append((tokens[:3], reason, required))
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
    """Return (paths, note, from revision). A zero or unknown base diffs head against its parent."""
    if base and base != ZERO_SHA:
        try:
            merge_base = git("merge-base", base, head).strip()
            return (git("diff", "--name-only", "--no-renames", merge_base, head).split(),
                    f"diff against {merge_base[:12]}", merge_base)
        except subprocess.CalledProcessError:
            pass
    return (git("diff", "--name-only", "--no-renames", f"{head}~1", head).split(),
            "new branch or unknown base: diff against the parent of the head", f"{head}~1")


def gtest_key(name):
    """The Suite.Test of a gtest name: a parameterized instance Prefix/Suite.Test/0 loses its prefix and index."""
    return re.sub(r"/\d+$", "", re.sub(r"^[^/]+/", "", name))


def test_names(lines):
    """Suite.Test for each TEST, TEST_F or TEST_P line."""
    return [f"{match.group(1)}.{match.group(2)}" for match in map(TEST_MACRO.match, lines) if match]


HUNK_HEADER = re.compile(r"^@@ -\d+(?:,\d+)? \+(\d+)(?:,(\d+))? @@")


def changed_test_sources(from_rev, head, paths):
    """Return (added, changed) for the changed files under tests/.

    added: {Suite.Test: test file} for each TEST line the push adds.
    changed: {test file: [Suite.Test]} for each changed file: the tests whose source the push changes at head.
    A test's source runs from its TEST line to the line before the next TEST line. A change above the
    first TEST line (a shared helper) changes every test in the file. A deleted file has no changed tests.
    """
    sources = [p for p in paths if p.startswith("tests/")]
    added, edited = {}, {}
    if from_rev and sources:
        current = None
        for line in git("diff", "-U0", "--no-renames", from_rev, head, "--", *sources).splitlines():
            if line.startswith("+++ "):
                current = line[len("+++ b/"):] if line.startswith("+++ b/") else None
            elif line.startswith("@@") and current is not None:
                match = HUNK_HEADER.match(line)
                start, count = int(match.group(1)), int(match.group(2) or 1)
                # A pure deletion (count 0) marks the lines on both sides of the removed lines.
                edited.setdefault(current, set()).update(range(start, start + count) if count else [start, start + 1])
            elif line.startswith("+") and current is not None:
                for name in test_names([line[1:]]):
                    added.setdefault(name, current)
    changed = {}
    for path in sources:
        try:
            lines = git("show", f"{head}:{path}").splitlines()
        except subprocess.CalledProcessError:
            changed[path] = []
            continue
        starts = []
        for number, line in enumerate(lines, 1):
            match = TEST_MACRO.match(line)
            if match:
                starts.append((number, f"{match.group(1)}.{match.group(2)}"))
        touched = edited.get(path, set())
        names = []
        for index, (first, name) in enumerate(starts):
            last = starts[index + 1][0] - 1 if index + 1 < len(starts) else float("inf")
            if any(first <= line <= last for line in touched):
                names.append(name)
        if starts and any(line < starts[0][0] for line in touched):
            names = [name for _, name in starts]
        changed[path] = names
    return added, changed


def commit_in_clone(sha):
    return subprocess.run(["git", "cat-file", "-e", f"{sha}^{{commit}}"], capture_output=True).returncode == 0


def is_ancestor(sha, head):
    return subprocess.run(["git", "merge-base", "--is-ancestor", sha, head], capture_output=True).returncode == 0


def github_runs(workflow, branch):
    """Push runs of the workflow on the branch that succeeded, newest first (GitHub Actions REST API)."""
    api = os.environ.get("GITHUB_API_URL", "https://api.github.com")
    query = urllib.parse.urlencode({"branch": branch, "event": "push", "status": "success", "per_page": 100})
    url = f"{api}/repos/{os.environ['GITHUB_REPOSITORY']}/actions/workflows/{workflow}/runs?{query}"
    request = urllib.request.Request(url, headers={
        "Accept": "application/vnd.github+json",
        "Authorization": f"Bearer {os.environ['GITHUB_TOKEN']}",
        "X-GitHub-Api-Version": "2022-11-28",
    })
    with urllib.request.urlopen(request, timeout=30) as response:
        return json.load(response)["workflow_runs"]


def fallback_base(args, why):
    """The named fallback: github.event.before when it is known, else the parent of the head."""
    if args.base and args.base != ZERO_SHA:
        return args.base, f"WARNING: {why}; fell back to github.event.before {args.base[:12]}"
    return None, f"WARNING: {why}; fell back to the parent of the head (the last commit)"


def choose_base(args):
    """Return (base commit or None, reason). The reason names the base and why it was chosen.

    A workflow_dispatch base override wins and must be an ancestor of head, or the job fails. With --workflow,
    the base is the head of the newest successful push run of that workflow on this branch whose head is an
    ancestor of head, so a failed or cancelled run never becomes the base. Without such a run, or when the API
    cannot be read, the fallback base is named as a WARNING.
    """
    if args.base_override:
        if not commit_in_clone(args.base_override) or not is_ancestor(args.base_override, args.head):
            raise SelectionError(f"base override {args.base_override} is not a commit on the history of {args.head}")
        return args.base_override, f"base {args.base_override[:12]} from the workflow_dispatch base input"
    if not args.workflow:
        return args.base, "base from --base"
    branch = os.environ.get("GITHUB_REF_NAME", "")
    missing = [name for name in ("GITHUB_TOKEN", "GITHUB_REPOSITORY") if not os.environ.get(name)]
    if not branch:
        missing.append("GITHUB_REF_NAME")
    if missing:
        return fallback_base(args, f"the automatic base needs {', '.join(missing)}, which is not set")
    try:
        runs = github_runs(args.workflow, branch)
    except (OSError, ValueError, KeyError) as error:
        return fallback_base(args, f"the GitHub API could not list the runs of {args.workflow} ({error})")
    rejected = []
    for run in runs:
        sha = run.get("head_sha", "")
        if run.get("conclusion") != "success" or run.get("event") != "push" or run.get("head_branch") != branch:
            continue
        label = f"run {run.get('id')} ({sha[:12]})"
        if not commit_in_clone(sha):
            rejected.append(f"{label} is not in the clone")
        elif is_ancestor(sha, args.head):
            skipped = f"; skipped successful runs: {'; '.join(rejected)}" if rejected else ""
            return sha, (f"base {sha[:12]}: head of successful push run {run.get('id')} of {args.workflow} "
                         f"on {branch}, the newest such run whose head is an ancestor of HEAD{skipped}")
        else:
            rejected.append(f"{label} is not an ancestor of HEAD")
    detail = f"; rejected: {'; '.join(rejected)}" if rejected else ""
    return fallback_base(args, f"no successful push run of {args.workflow} on {branch} has an ancestor of HEAD as its head{detail}")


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
    smoke = parse_entries(os.path.join(args.root, SMOKE_FILE), (2,))
    mapping = parse_map(os.path.join(args.root, MAP_FILE))
    targets = read_targets(args.targets, smoke) if args.targets else None
    if args.paths:
        with open(args.paths, encoding="utf-8") as handle:
            paths, base_note, from_rev = [line.strip() for line in handle if line.strip()], "paths from file", None
    else:
        base, base_reason = choose_base(args)
        if base_reason.startswith("WARNING"):
            print(f"::warning title=Targeted base fallback::{base_reason}")
        paths, diff_note, from_rev = changed_paths(base, args.head)
        base_note = f"{base_reason}. {diff_note}"
    added, changed = changed_test_sources(from_rev, args.head, paths)
    targeted = {}
    unmapped, no_test = [], []
    skipped = []
    for path in paths:
        matches = [(tokens, reason, required) for tokens, reason, required in mapping if glob_regex(tokens[0]).match(path)]
        if not matches:
            unmapped.append(path)
        for tokens, reason, required in matches:
            if tokens[1] == "-":
                no_test.append({"path": path, "glob": tokens[0], "reason": reason})
                continue
            key = (tokens[1], tokens[2])
            entry = targeted.setdefault(key, {"executable": tokens[1], "filter": tokens[2], "reasons": [], "paths": [],
                                              "required": False})
            entry["required"] = entry["required"] or required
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
        "added": added,
        "changed": changed,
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


def gtest_roles(build_dir):
    """(executable, gtest filter, labels) for each gtest registration in the configured build."""
    listing = subprocess.run(["ctest", "--test-dir", build_dir, "--show-only=json-v1"],
                             capture_output=True, text=True, check=True).stdout
    entries = []
    for test in json.loads(listing)["tests"]:
        command = test.get("command") or []
        gtest_args = [arg for arg in command if arg.startswith("--gtest_filter=")]
        if not gtest_args:
            continue
        found = [p["value"] for p in test.get("properties", []) if p["name"] == "LABELS"]
        entries.append((pr_gate.executable_name(command[0]), gtest_args[0][len("--gtest_filter="):],
                        found[0] if found else []))
    return entries


def test_role(entries, executable, name):
    """The single role label of the registration that selects name in executable, or None."""
    for exe, gtest_filter, labels in entries:
        if exe == executable and pr_gate.gtest_filter_selects(name, gtest_filter) and len(labels) == 1:
            return labels[0]
    return None


def load_durations(path, column):
    """Measured seconds per gtest name. Each line: '<Suite.Test> <linux seconds> <macos seconds>'."""
    index = DURATION_COLUMNS.index(column) + 1
    durations = {}
    with open(path, encoding="utf-8") as handle:
        for raw in handle:
            fields = raw.split("#", 1)[0].split()
            if fields and fields[index] != UNMEASURED_MARK:
                durations[fields[0]] = float(fields[index])
    return durations


def refresh_durations(args):
    """Rewrite the durations file from the gtest reports of the source runs its header names."""
    path = os.path.join(args.root, DURATIONS_FILE)
    with open(path, encoding="utf-8") as handle:
        sources = {m.groups() for m in map(DURATION_SOURCE.match, handle) if m}
    if not sources:
        raise SelectionError(f"{DURATIONS_FILE} names no source run; add '# source <platform> <run id> <commit>' lines")
    sources = sorted(sources, key=lambda source: (DURATION_COLUMNS.index(source[0]), int(source[1])))
    best = {column: {} for column in DURATION_COLUMNS}
    for platform, run, _ in sources:
        reports = sorted(glob.glob(os.path.join(args.dir, platform, run, "gtest", "*.xml")))
        if not reports:
            raise SelectionError(f"no gtest reports for {platform} run {run} under {args.dir}")
        for report in reports:
            try:
                cases = list(ET.parse(report).getroot().iter("testcase"))
            except ET.ParseError as error:
                raise SelectionError(f"unreadable gtest report {report}: {error}") from error
            for case in cases:
                name = f"{case.get('classname')}.{case.get('name')}"
                best[platform][name] = max(best[platform].get(name, 0.0), float(case.get("time", "0")))
    lines = [DURATIONS_HEADER]
    lines += [f"# source {platform} {run} {commit}\n" for platform, run, commit in sources]
    for name in sorted(set(best["linux"]) | set(best["macos"])):
        seconds = [f"{best[column][name]:.3f}" if name in best[column] else UNMEASURED_MARK
                   for column in DURATION_COLUMNS]
        lines.append(f"{name} {' '.join(seconds)}\n")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("".join(lines))
    print(f"Durations: {len(best['linux'])} linux and {len(best['macos'])} macos measured tests from "
          f"{len(sources)} source runs")
    return 0


def makespan(loads, workers):
    """Estimated test-step time: each executable runs whole, longest first, on the given workers."""
    lanes = [0.0] * max(1, workers)
    for load in sorted(loads.values(), reverse=True):
        lanes[lanes.index(min(lanes))] += load
    return max(lanes)


def expand(args):
    if args.budget_seconds is not None and not args.duration_column:
        raise SelectionError("--budget-seconds needs --duration-column")
    with open(os.path.join(args.out, "plan.json"), encoding="utf-8") as handle:
        plan_data = json.load(handle)
    executables, unbuilt = pr_gate.gtest_executables(args.build_dir)
    paths = {pr_gate.executable_name(exe): exe for exe in executables}
    selected, order, problems = {}, [], []
    targeted_seen, dropped = {}, {}
    required_names = set()
    roles = gtest_roles(args.build_dir)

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
            targeted_seen[name] = exe
            role = test_role(roles, exe, name)
            if role is None:
                problems.append(f"ROLE UNKNOWN: {name} in {exe} has no single role label")
            elif role not in PR_ROLES:
                dropped[name] = (exe, role)
            else:
                add(name, exe, f"targeted: {'; '.join(entry['reasons'])} (changed: {', '.join(entry['paths'])})")
                if entry.get("required"):
                    required_names.add(name)

    smoke_names = {name for name in order if any(r.startswith("smoke: ") for r in selected[name]["reasons"])}
    # Budget tiers: 0 smoke, 1 required tests, 2 tests the push adds, 3 tests whose source the push changes, 4 the rest.
    added = plan_data.get("added", {})
    changed_in = {}
    for path, names in plan_data.get("changed", {}).items():
        for name in names:
            changed_in.setdefault(name, path)
    tier = {}
    for name in order:
        key = gtest_key(name)
        if name in smoke_names:
            tier[name] = 0
            continue
        if key in added:
            selected[name]["reasons"].append(f"direct: added by this push in {added[key]}")
        elif key in changed_in:
            selected[name]["reasons"].append(f"direct: test source changed in {changed_in[key]}")
        if name in required_names:
            selected[name]["reasons"].append("required: the map marks this entry's tests as required")
            tier[name] = 1
        else:
            tier[name] = 2 if key in added else 3 if key in changed_in else 4
    seen_keys = {gtest_key(name) for name in list(targeted_seen) + order}
    not_selected = sorted(name for name in added if name not in seen_keys)
    direct = [name for name in order
              if name not in smoke_names and (gtest_key(name) in added or gtest_key(name) in changed_in)]
    budget = args.budget_seconds
    kept, residual, unmeasured, estimate = list(order), [], [], None
    direct_residual, direct_alone, required_residual = [], 0.0, []
    if budget is not None:
        durations = load_durations(os.path.join(args.root, DURATIONS_FILE), args.duration_column)
        kept, loads, seconds_of = [], {}, {}
        for name in sorted(order, key=lambda n: (tier[n], n)):
            exe = selected[name]["executable"]
            seconds = durations.get(name)
            if seconds is None:
                seconds = UNMEASURED_SECONDS
                unmeasured.append(name)
            seconds_of[name] = seconds
            trial = dict(loads)
            trial[exe] = trial.get(exe, 0.0) + seconds
            if tier[name] == 0 or makespan(trial, args.jobs) <= budget:
                loads = trial
                kept.append(name)
            else:
                residual.append(name)
        estimate = makespan(loads, args.jobs)
        direct_loads = {}
        for name in direct:
            exe = selected[name]["executable"]
            direct_loads[exe] = direct_loads.get(exe, 0.0) + seconds_of[name]
        direct_alone = makespan(direct_loads, args.jobs)
        direct_residual = [name for name in residual if name in direct]
        required_residual = [name for name in residual if name in required_names]

    filter_text = ":".join(kept)
    with open(os.path.join(args.out, "selected-filter.txt"), "w", encoding="utf-8") as handle:
        handle.write(filter_text + "\n")
    with open(os.path.join(args.out, "residual.txt"), "w", encoding="utf-8") as handle:
        handle.write("".join(f"{name}\t{selected[name]['executable']}\n" for name in residual))
    lines = [
        "## Foundation test selection",
        "",
        f"Diff: {plan_data['base_note']}. Changed paths: {len(plan_data['changed'])}.",
        f"Smoke selection: {len(plan_data['smoke'])} tests. Targeted entries: {len(plan_data['targeted'])}. "
        f"Targeted tests before the role filter: {len(targeted_seen)}. Dropped by the role filter (not PR-tier): "
        f"{len(dropped)}. Tests selected in total: {len(kept)}.",
        "",
    ]
    if dropped:
        counts = {}
        for name, (exe, role) in dropped.items():
            counts[role] = counts.get(role, 0) + 1
        lines += ["Role filter dropped: " + ", ".join(f"{role} {n}" for role, n in sorted(counts.items())) + ". "
                  + ", ".join(f"`{name}`" for name in dropped), ""]
    if budget is not None:
        lines += [
            f"Budget guard: estimated test step {estimate:.0f} s with {args.jobs} worker(s); budget {budget:.0f} s "
            f"(durations column {args.duration_column}, {DURATIONS_FILE}). Tests with no measured duration are "
            f"estimated at {UNMEASURED_SECONDS:.0f} s: {len(unmeasured)}.",
            "",
        ]
        if direct:
            lines += [f"Tests the push adds or changes run before the cut: {len(direct)} selected, "
                      f"{len(direct_residual)} residual. Their estimate alone is {direct_alone:.0f} s.", ""]
        if required_names:
            lines += [f"Required by the map: {len(required_names)} selected, {len(required_residual)} residual.", ""]
        if direct_alone > budget:
            lines += [f"DIRECT TESTS ALONE EXCEED THE BUDGET: estimated {direct_alone:.0f} s against the {budget:.0f} s "
                      "budget. The residual among them: " + ", ".join(f"`{name}`" for name in direct_residual), ""]
    if not_selected:
        lines += ["ADDED TEST NOT SELECTED: " + ", ".join(f"`{name}` ({added[name]})" for name in not_selected)
                  + " is in no map entry built on this platform, so it does not run.", ""]
    if required_residual:
        lines += ["REQUIRED TEST NOT RUN: " + ", ".join(f"`{name}` ({selected[name]['executable']})" for name in required_residual)
                  + " is required by the map for a changed path, but does not fit the budget. It must be run locally "
                  "before a card that depends on it is accepted.", ""]
    if residual:
        lines += [
            f"RESIDUAL: {len(residual)} selected tests are NOT run on this push because the estimated test step "
            "reached the budget. They must be run locally before a card that depends on them is accepted: "
            + ", ".join(f"`{name}` ({selected[name]['executable']})" for name in residual),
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
    for name in kept:
        info = selected[name]
        lines.append(f"| `{name}` | {info['executable']} | {' / '.join(info['reasons'])} |")
    lines.append("")
    report = "\n".join(lines) + "\n"
    with open(os.path.join(args.out, "selection-report.md"), "w", encoding="utf-8") as handle:
        handle.write(report)
    print(f"Selected tests: {len(kept)}; dropped by the role filter: {len(dropped)}")
    if budget is not None:
        print(f"Estimated test step: {estimate:.0f} s (budget {budget:.0f} s); residual tests: {len(residual)}")
        print(f"Tests the push adds or changes: {len(direct)} selected, {len(direct_residual)} residual; "
              f"their estimate alone {direct_alone:.0f} s")
    if residual:
        print(f"::warning title=Test budget residual::{len(residual)} selected tests not run on this push; see the selection report")
    for name in required_residual:
        print(f"::warning title=Required test not run::{name} ({selected[name]['executable']}) is required by the map "
              "but does not fit the budget")
    for name in not_selected:
        print(f"::warning title=Added test not selected::{name} ({added[name]}) is in no map entry built on this platform")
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
    smoke = parse_entries(os.path.join(args.root, SMOKE_FILE), (2,))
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


def suite_candidates(text):
    """Suite -> candidate gtest names of its tests in a built executable, for the suites a test file defines.

    A parameterized test takes the name Prefix/Suite.Test/Index for each instantiation of its suite;
    an unprefixed instantiation has an empty Prefix. Index 0 stands for every index.
    """
    prefixes = {}
    for prefix, suite in GTEST_INSTANTIATION.findall(text):
        prefixes.setdefault(suite, []).append(prefix)
    candidates = {}
    for macro, suite, test in GTEST_DEFINITION.findall(text):
        names = candidates.setdefault(suite, set())
        if macro == "TEST_P":
            names.update(f"{p}/{suite}.{test}/0" if p else f"{suite}.{test}/0" for p in prefixes.get(suite, [""]))
        else:
            names.add(f"{suite}.{test}")
    return candidates


def check(args):
    mapping = parse_map(os.path.join(args.root, MAP_FILE))
    regexes = [glob_regex(tokens[0]) for tokens, _, _ in mapping]
    tracked = git("ls-files").split()
    covered = [p for p in tracked if p.startswith(("src/", "include/", "tests/", "cmake/")) or p == "CMakeLists.txt"]
    uncovered = [p for p in covered if not any(r.match(p) for r in regexes)]
    for path in uncovered:
        print(f"UNMAPPED: {path} has no entry in {MAP_FILE}")
    # Each test source file with a real executable: every suite it defines must be selected by one of its entries.
    filters = {}
    for tokens, _, _ in mapping:
        path, executable, gtest_filter = tokens
        if executable != "-" and path.startswith("tests/") and path.endswith(".cpp") and not re.search(r"[*?]", path):
            filters.setdefault(path, []).append(gtest_filter)
    unselected = []
    for path, gtest_filters in sorted(filters.items()):
        with open(os.path.join(args.root, path), encoding="utf-8") as handle:
            candidates = suite_candidates(handle.read())
        for suite, names in sorted(candidates.items()):
            if not any(pr_gate.gtest_filter_selects(name, f) for name in names for f in gtest_filters):
                unselected.append(suite)
                print(f"UNSELECTED SUITE: {suite} is defined in {path}; no map entry for that file selects it")
    return 1 if uncovered or unselected else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--root", default=os.getcwd(), help="repository root")
    sub = parser.add_subparsers(dest="command", required=True)

    p = sub.add_parser("plan")
    p.add_argument("--base", help="commit before the push (github.event.before); the fallback base with --workflow")
    p.add_argument("--workflow", help="workflow file name: the base is the newest successful push run of it on this "
                                      "branch (needs GITHUB_TOKEN, GITHUB_REPOSITORY and GITHUB_REF_NAME)")
    p.add_argument("--base-override", default="", help="commit that overrides the automatic base (workflow_dispatch input)")
    p.add_argument("--head", default="HEAD")
    p.add_argument("--paths", help="file of changed paths, instead of git diff (for local checks)")
    p.add_argument("--targets", help="executables this platform builds; smaller than the full selection")
    p.add_argument("--out", required=True)
    p.set_defaults(run=plan)

    e = sub.add_parser("expand")
    e.add_argument("--out", required=True, help="directory written by plan")
    e.add_argument("--build-dir", required=True)
    e.add_argument("--timeout", type=int, default=300, help="seconds to list one executable's tests")
    e.add_argument("--budget-seconds", type=float, help="test-step budget; enables the budget guard")
    e.add_argument("--duration-column", choices=DURATION_COLUMNS, help="durations column for this platform (with --budget-seconds)")
    e.add_argument("--jobs", type=int, default=1, help="parallel workers the test step uses (with --budget-seconds)")
    e.add_argument("--summary", default=os.environ.get("GITHUB_STEP_SUMMARY"))
    e.set_defaults(run=expand)

    d = sub.add_parser("durations")
    d.add_argument("--dir", required=True, help="download root: <dir>/<platform>/<run id>/gtest/*.xml for each source run")
    d.set_defaults(run=refresh_durations)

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
