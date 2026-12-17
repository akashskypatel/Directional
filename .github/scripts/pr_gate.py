#!/usr/bin/env python3
"""PR gate: run each gtest executable once, then ratchet against known failures.

Every gtest executable that CTest registers runs as one process with the corpus
tests filtered out, in parallel across executables. Its --gtest_output XML names
each test that ran. The gate passes only when:

  * every executable CTest registers was built and produced an XML report
    (an unbuilt executable, a crash, a timeout or a missing report fails);
  * every failing test is listed as a known failure;
  * every listed test still fails (a listed test that passes, is skipped or no
    longer exists must be removed from the list).

A test an executable did not report takes the result its log shows, if the log has
one. Otherwise it counts as failed, or as not run when the executable hit the crash
cap (the gate still fails). Listed tests that still fail
are reported in the job summary and do not fail the gate. Stdlib only.
With --executables, the gate covers only the named executables and the tests the
gtest filter selects; a listed test outside that filter is not stale. Each named
executable must select at least one test.
Exit status 0 means the gate holds; 1 means it does not or the inputs are unusable.
"""

import argparse
import concurrent.futures
import json
import os
import re
import subprocess
import sys
import time
import xml.etree.ElementTree as ET


def gtest_executables(build_dir):
    """Return (executables, unbuilt).

    executables: the gtest executables that CTest registers, in listing order.
    unbuilt: CTest test names that have no command: CMake registers
    <target>_NOT_BUILT for a target whose executable was not built, and CTest
    omits the command for an executable path that does not exist.
    """
    listing = subprocess.run(
        ["ctest", "--test-dir", build_dir, "--show-only=json-v1"],
        capture_output=True, text=True, check=True,
    )
    executables, unbuilt = [], []
    for test in json.loads(listing.stdout)["tests"]:
        command = test.get("command")
        if command is None:
            unbuilt.append(test["name"])
            continue
        if any(arg.startswith("--gtest_filter=") for arg in command) and command[0] not in executables:
            executables.append(command[0])
    return executables, unbuilt


def executable_name(path):
    """The target name of a test executable path: its basename without a .exe suffix."""
    name = os.path.basename(path)
    return name[:-4] if name.endswith(".exe") else name


def gtest_args(gtest_filter):
    return [f"--gtest_filter={gtest_filter}", "--gtest_also_run_disabled_tests"]


def _pattern_matches(pattern, name):
    regex = re.escape(pattern).replace(r"\*", ".*").replace(r"\?", ".")
    return re.fullmatch(regex, name) is not None


def gtest_filter_selects(name, gtest_filter):
    """True when a gtest --gtest_filter (positive patterns, then -negative patterns) selects name."""
    positive, dash, negative = gtest_filter.partition("-")
    positives = positive.split(":") if positive else ["*"]
    negatives = negative.split(":") if dash and negative else []
    return any(_pattern_matches(p, name) for p in positives) and not any(
        _pattern_matches(n, name) for n in negatives)


def list_tests(executable, cwd, gtest_filter, timeout):
    """Names of the tests gtest would run, as Suite.Test (parameterized: Prefix/Suite.Test/N)."""
    out = subprocess.run(
        [executable, "--gtest_list_tests", *gtest_args(gtest_filter)],
        cwd=cwd, capture_output=True, text=True, check=True, timeout=timeout,
    ).stdout
    names, suite = [], None
    for line in out.splitlines():
        if not line.strip():
            continue
        if not line.startswith(" "):
            suite = line.split("#")[0].strip()[:-1]
        else:
            names.append(f"{suite}.{line.strip().split('  #')[0].strip()}")
    return names


def read_report(xml_path):
    """Return {name: 'passed' | 'failed' | 'skipped'} from a gtest XML report."""
    results = {}
    for case in ET.parse(xml_path).getroot().iter("testcase"):
        name = f"{case.get('classname')}.{case.get('name')}"
        tags = {child.tag for child in case}
        if tags & {"failure", "error"}:
            status = "failed"
        elif "skipped" in tags:
            status = "skipped"
        else:
            status = "passed"
        results[name] = status
    return results


# Each crash reruns the executable from the start, so a run with many crashing tests
# takes time in proportion to the number of crashes. Past this cap the gate stops
# rerunning, names the executable, and fails; the tests with no logged result are not run.
MAX_CRASH_RERUNS = 10


def test_left_running(log_path):
    """The test gtest started last and never finished, or None."""
    running = None
    with open(log_path, encoding="utf-8", errors="replace") as log:
        for line in log:
            if line.startswith("[ RUN      ] "):
                names = line[len("[ RUN      ] "):].split()
                running = names[0] if names else None
            elif line.startswith(("[       OK ] ", "[  FAILED  ] ", "[  SKIPPED ] ")):
                running = None
    return running


def log_tail(log_path, lines=30):
    with open(log_path, encoding="utf-8", errors="replace") as log:
        return "".join(log.readlines()[-lines:]).rstrip()


GTEST_RESULT_LINE = re.compile(r"^\[ +(OK|FAILED|SKIPPED) +\] (\S+) \(\d+ ms\)")
GTEST_RESULT_STATUS = {"OK": "passed", "FAILED": "failed", "SKIPPED": "skipped"}


def logged_results(log_paths):
    """{name: status} from the per-test result lines of gtest logs; later logs win."""
    statuses = {}
    for log_path in log_paths:
        with open(log_path, encoding="utf-8", errors="replace") as log:
            for line in log:
                match = GTEST_RESULT_LINE.match(line)
                if match:
                    statuses[match.group(2)] = GTEST_RESULT_STATUS[match.group(1)]
    return statuses


def run_executable(executable, cwd, gtest_filter, report_dir, timeout):
    """Run one executable, isolating crashes.

    A run that writes no XML report has crashed. The test gtest started last is
    recorded as crashed, and the executable runs again with that test excluded,
    so the remaining tests still get results. Returns
    (name, results, crashes, problems, seconds); crashes are (name, test, exit status, log tail).
    """
    name = os.path.basename(executable)
    try:
        expected = list_tests(executable, cwd, gtest_filter, timeout)
    except subprocess.TimeoutExpired:
        return name, {}, [], [f"EXECUTABLE DID NOT LIST TESTS: {name} (timeout after {timeout} s)"], 0.0
    except (OSError, subprocess.CalledProcessError) as error:
        return name, {}, [], [f"EXECUTABLE DID NOT LIST TESTS: {name} ({error})"], 0.0
    if not expected:
        return name, {}, [], [], 0.0  # no selected test: nothing to run
    started = time.monotonic()
    reported, crashes, crashed_tests, problems = {}, [], [], []
    logs, finished = [], False
    current_filter, attempt, capped = gtest_filter, 0, False
    while True:
        suffix = f".{attempt}" if attempt else ""
        xml_path = os.path.join(report_dir, f"{name}{suffix}.xml")
        log_path = os.path.join(report_dir, f"{name}{suffix}.log")
        logs.append(log_path)
        returncode = None
        try:
            with open(log_path, "w", encoding="utf-8") as log:
                done = subprocess.run(
                    [executable, *gtest_args(current_filter), f"--gtest_output=xml:{xml_path}"],
                    cwd=cwd, stdout=log, stderr=subprocess.STDOUT, timeout=timeout,
                )
            returncode = done.returncode
        except subprocess.TimeoutExpired:
            problems.append(f"EXECUTABLE DID NOT REPORT: {name} (timeout after {timeout} s)")
            break
        try:
            report = read_report(xml_path)
        except (OSError, ET.ParseError):
            crashed = test_left_running(log_path)
            if crashed is None or crashed in crashed_tests or returncode == 0:
                problems.append(
                    f"EXECUTABLE DID NOT REPORT: {name} (exit status {returncode}; "
                    f"no crashing test identified; log {log_path})")
                break
            crashes.append((name, crashed, returncode, log_tail(log_path)))
            crashed_tests.append(crashed)
            if len(crashed_tests) > MAX_CRASH_RERUNS:
                capped = True
                problems.append(
                    f"EXECUTABLE CRASHED TOO OFTEN: {name} (more than {MAX_CRASH_RERUNS} crashing tests; "
                    f"tests with no logged result did not run; last crash {crashed})")
                break
            separator = ":" if "-" in current_filter else "-"
            current_filter = f"{current_filter}{separator}{crashed}"
            attempt += 1
            continue
        reported.update(report)
        finished = True
        break
    # A run that wrote no report still shows each finished test in its log. Past the
    # crash cap, tests that never ran are not run; they are not failures.
    logged = {} if finished else logged_results(logs)
    missing = "not run" if capped else "failed"
    results = {test: reported.get(test, logged.get(test, missing)) for test in expected}
    for test, status in reported.items():
        results.setdefault(test, status)
    for test in crashed_tests:
        results[test] = "crashed"
    return name, results, crashes, problems, time.monotonic() - started


def load_known(path):
    """Ordered test names from the known-failure file; duplicates are an error."""
    names = []
    with open(path, encoding="utf-8") as handle:
        for line in handle:
            entry = line.strip()
            if entry and not entry.startswith("#"):
                names.append(entry)
    duplicates = sorted({n for n in names if names.count(n) > 1})
    if duplicates:
        raise ValueError(f"duplicate known-failure entries: {duplicates}")
    return names


def evaluate(results, known, gtest_filter=None):
    """Classify the outcome. Returns (problems, known_failing, counts).

    With a gtest_filter, a listed test outside it is outside the selection: it is
    neither run nor stale. Without one, every listed test is in scope.
    """
    known_set = set(known)
    problems = []
    known_failing = []
    for name in sorted(results):
        if results[name] == "failed" and name not in known_set:
            problems.append(f"NEW FAILURE: {name}")
        if results[name] == "crashed":
            problems.append(f"CRASH, never matched against the known-failure list: {name}")
    for name in known:
        status = results.get(name)
        if status is None and gtest_filter is not None and not gtest_filter_selects(name, gtest_filter):
            continue  # outside this run's selection
        if status is None:
            problems.append(f"STALE, no such test in the run (remove it from the list): {name}")
        elif status == "passed":
            problems.append(f"FIXED, remove it from the list: {name}")
        elif status == "skipped":
            problems.append(f"LISTED BUT SKIPPED, restore the test or remove it from the list: {name}")
        elif status == "crashed":
            problems.append(f"LISTED BUT CRASHED, fix the crash; the list cannot cover it: {name}")
        elif status == "not run":
            continue  # the executable hit the crash cap; its NOT RUN problem already fails the gate
        else:
            known_failing.append(name)
    counts = {
        "passed": sum(1 for s in results.values() if s == "passed"),
        "skipped": sum(1 for s in results.values() if s == "skipped"),
        "crashed": sum(1 for s in results.values() if s == "crashed"),
        "not_run": sum(1 for s in results.values() if s == "not run"),
        "known_failing": len(known_failing),
        "new_failures": sum(1 for p in problems if p.startswith("NEW FAILURE")),
        "fixed": sum(1 for p in problems if p.startswith("FIXED")),
        "stale": sum(1 for p in problems if p.startswith("STALE")),
    }
    return problems, known_failing, counts


def write_summary(path, platform, verdict, counts, known, known_failing, problems, timings, wall, crashes):
    lines = [
        f"## {platform} PR gate",
        "",
        f"Result: **{verdict}**. Wall time for the executable runs: {wall:.0f} s.",
        "",
        "| Measure | Count |",
        "| --- | ---: |",
        f"| Passed | {counts['passed']} |",
        f"| Known failures (listed, still failing) | {counts['known_failing']} |",
        f"| Skipped | {counts['skipped']} |",
    ] + ([f"| Crashed | {counts['crashed']} |"] if counts["crashed"] else []) + (
        [f"| Not run | {counts['not_run']} |"] if counts["not_run"] else []
    ) + [
        f"| New failures | {counts['new_failures']} |",
        f"| Fixed, to remove from the list | {counts['fixed']} |",
        f"| Stale list entries | {counts['stale']} |",
        f"| Known-failure list entries | {len(known)} |",
        "",
        "| Executable | Seconds |",
        "| --- | ---: |",
    ] + [f"| {name} | {seconds:.0f} |" for name, seconds in timings] + [""]
    if problems:
        lines += ["### Problems", ""] + [f"- {p}" for p in problems] + [""]
    for exe, test, returncode, tail in crashes:
        lines += [
            f"<details><summary>Crash in {exe}: {test} (exit status {returncode})</summary>",
            "",
            "```",
            tail,
            "```",
            "",
            "</details>",
            "",
        ]
    lines += [
        "<details><summary>Known failures</summary>",
        "",
    ] + [f"- {name}" for name in known_failing] + ["", "</details>", ""]
    with open(path, "a", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--build-dir", required=True)
    parser.add_argument("--known", required=True, help="known-failure list (gtest names)")
    parser.add_argument("--report-dir", required=True)
    parser.add_argument("--platform", default="Linux", help="platform name for the job summary")
    parser.add_argument("--jobs", type=int, default=os.cpu_count() or 1)
    parser.add_argument("--timeout", type=int, default=1800, help="seconds per executable")
    parser.add_argument(
        "--gtest-filter",
        default="-*SurfaceCellDesignAcceptance*:*SurfaceCellDesignD4RimCensus*",
        help="gtest filter selecting the tests the gate runs",
    )
    parser.add_argument(
        "--executables",
        help="executable names, separated by spaces or commas, that this run must build and run; each must select "
        "at least one test. Other executables and unbuilt targets are out of scope. "
        "Default: every executable CTest registers, and every one must be built.",
    )
    parser.add_argument(
        "--summary",
        default=os.environ.get("GITHUB_STEP_SUMMARY"),
        help="file to append a Markdown summary to (default: $GITHUB_STEP_SUMMARY)",
    )
    args = parser.parse_args()

    try:
        known = load_known(args.known)
        executables, unbuilt = gtest_executables(args.build_dir)
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        print(f"FAIL: cannot read test inputs: {error}", file=sys.stderr)
        return 1
    scope_problems = []
    if args.executables is not None:
        wanted = [name for name in args.executables.replace(",", " ").split() if name]
        built = {executable_name(exe) for exe in executables}
        scope_problems = [f"EXECUTABLE NOT BUILT OR MISSING: {name}" for name in wanted if name not in built]
        executables = [exe for exe in executables if executable_name(exe) in wanted]
        unbuilt = []
    if not executables and not unbuilt:
        print("FAIL: CTest registers no gtest executables", file=sys.stderr)
        return 1
    os.makedirs(args.report_dir, exist_ok=True)

    started = time.monotonic()
    outcomes = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futures = [
            pool.submit(run_executable, exe, args.build_dir, args.gtest_filter, args.report_dir, args.timeout)
            for exe in executables
        ]
        for future in futures:
            outcomes.append(future.result())
    wall = time.monotonic() - started

    results, timings, crashes = {}, [], []
    problems = [f"EXECUTABLE NOT BUILT OR MISSING, CTest test has no command: {name}" for name in unbuilt]
    problems += scope_problems
    for name, exe_results, exe_crashes, exe_problems, seconds in outcomes:
        timings.append((name, seconds))
        problems += exe_problems
        if args.executables is not None and not exe_results and not exe_problems:
            problems.append(f"NO SELECTED TEST in executable: {name}")
        crashes += exe_crashes
        for test, status in exe_results.items():
            if test in results:
                problems.append(f"DUPLICATE TEST NAME across executables: {test}")
            results[test] = status

    if not results:
        problems.append("NO TESTS: the executables reported no tests")

    ratchet_problems, known_failing, counts = evaluate(results, known, args.gtest_filter)
    problems += ratchet_problems
    verdict = "FAIL" if problems else "PASS"

    print(f"Executables: {len(executables)}, wall time {wall:.0f} s")
    for name, seconds in timings:
        print(f"  {name}: {seconds:.0f} s")
    print(f"Tests: {len(results)}")
    print(f"Passed: {counts['passed']}")
    print(f"Known failures (listed, still failing): {counts['known_failing']}")
    print(f"Skipped: {counts['skipped']}")
    if counts["crashed"]:
        print(f"Crashed: {counts['crashed']}")
    if counts["not_run"]:
        print(f"Not run: {counts['not_run']}")
    print(f"Known-failure list entries: {len(known)}")
    for name in known_failing:
        print(f"  known failure: {name}")
    for problem in problems:
        print(problem)
    for exe, test, returncode, tail in crashes:
        print(f"Crash in {exe}: {test} (exit status {returncode}); last log lines:")
        print(tail)
    print(f"Result: {verdict}")

    if args.summary:
        write_summary(args.summary, args.platform, verdict, counts, known, known_failing, problems, timings, wall, crashes)
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
