#!/usr/bin/env python3
"""Ratchet check for the Linux PR gate.

Compares a CTest JUnit report with the known-failure list. The gate passes only
when every failing test is listed and every listed test still fails:

  * a failing test that is not listed is a new failure;
  * a listed test that passes must be removed from the list;
  * a listed test that is skipped or absent from the report is stale.

Listed tests that still fail are reported as known failures and do not fail the
gate. Stdlib only. Exit status 0 means the ratchet holds; 1 means it does not or
the inputs are unusable.
"""

import argparse
import os
import sys
import xml.etree.ElementTree as ET


def load_junit(path):
    """Return {test name: 'passed' | 'failed' | 'skipped'} from a CTest JUnit file."""
    results = {}
    for case in ET.parse(path).getroot().iter("testcase"):
        name = case.get("name")
        tags = {child.tag for child in case}
        if tags & {"failure", "error"}:
            status = "failed"
        elif "skipped" in tags:
            status = "skipped"
        else:
            status = "passed"
        if name in results:
            raise ValueError(f"duplicate test name in JUnit report: {name}")
        results[name] = status
    return results


def load_known(path):
    """Return the ordered list of test names in the known-failure file."""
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


def evaluate(results, known):
    """Classify the outcome. Returns (problems, known_failing, counts)."""
    known_set = set(known)
    problems = []
    known_failing = []
    for name in sorted(results):
        status = results[name]
        if status == "failed" and name not in known_set:
            problems.append(f"NEW FAILURE: {name}")
    for name in known:
        status = results.get(name)
        if status is None:
            problems.append(f"STALE, no such test in the report (remove it from the list): {name}")
        elif status == "passed":
            problems.append(f"FIXED, remove it from the list: {name}")
        elif status == "skipped":
            problems.append(f"LISTED BUT SKIPPED, restore the test or remove it from the list: {name}")
        else:
            known_failing.append(name)
    counts = {
        "passed": sum(1 for s in results.values() if s == "passed"),
        "skipped": sum(1 for s in results.values() if s == "skipped"),
        "known_failing": len(known_failing),
        "new_failures": sum(1 for p in problems if p.startswith("NEW FAILURE")),
        "fixed": sum(1 for p in problems if p.startswith("FIXED")),
        "stale": sum(1 for p in problems if p.startswith("STALE")),
    }
    return problems, known_failing, counts


def write_summary(path, verdict, counts, known, known_failing, problems):
    lines = [
        "## Linux PR gate",
        "",
        f"Result: **{verdict}**",
        "",
        "| Measure | Count |",
        "| --- | ---: |",
        f"| Passed | {counts['passed']} |",
        f"| Known failures (listed, still failing) | {counts['known_failing']} |",
        f"| Skipped | {counts['skipped']} |",
        f"| New failures | {counts['new_failures']} |",
        f"| Fixed, to remove from the list | {counts['fixed']} |",
        f"| Stale list entries | {counts['stale']} |",
        f"| Known-failure list entries | {len(known)} |",
        "",
    ]
    if problems:
        lines += ["### Problems", ""] + [f"- {p}" for p in problems] + [""]
    lines += [
        "<details><summary>Known failures</summary>",
        "",
    ] + [f"- {name}" for name in known_failing] + ["", "</details>", ""]
    with open(path, "a", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--junit", required=True, help="CTest JUnit XML report")
    parser.add_argument("--known", required=True, help="known-failure list")
    parser.add_argument(
        "--summary",
        default=os.environ.get("GITHUB_STEP_SUMMARY"),
        help="file to append a Markdown summary to (default: $GITHUB_STEP_SUMMARY)",
    )
    args = parser.parse_args()

    try:
        results = load_junit(args.junit)
        known = load_known(args.known)
    except (OSError, ET.ParseError, ValueError) as error:
        print(f"FAIL: cannot read test inputs: {error}", file=sys.stderr)
        return 1
    if not results:
        print("FAIL: the JUnit report contains no tests", file=sys.stderr)
        return 1

    problems, known_failing, counts = evaluate(results, known)
    verdict = "FAIL" if problems else "PASS"

    print(f"Tests in report: {len(results)}")
    print(f"Passed: {counts['passed']}")
    print(f"Known failures (listed, still failing): {counts['known_failing']}")
    print(f"Skipped: {counts['skipped']}")
    print(f"Known-failure list entries: {len(known)}")
    for name in known_failing:
        print(f"  known failure: {name}")
    for problem in problems:
        print(problem)
    print(f"Result: {verdict}")

    if args.summary:
        write_summary(args.summary, verdict, counts, known, known_failing, problems)
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
