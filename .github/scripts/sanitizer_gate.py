#!/usr/bin/env python3
"""Sanitizer judge: fail on any sanitizer finding, or on a selected test that did not run.

Run after pr_gate.py has written its per-executable logs and gtest XML reports to
--report-dir. The scan reads every log, whatever the test statuses say, so a finding
fails the job even inside a test that is a known failure. LeakSanitizer and
recovering reports print without a crash, so the logs are the only evidence of them.

A smoke selection proves something only when each selected test runs. A selected
test with no report, or one that reports skipped, fails the job. The report names
every selected test with its status.

Exit status 0 means no finding, every selected test ran and was not skipped, and at
least one log was scanned; 1 means otherwise or unusable inputs.
"""

import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pr_gate  # noqa: E402  (same directory; reuses the CTest and gtest readers)

FINDING = re.compile(
    r"(ERROR|WARNING): (AddressSanitizer|LeakSanitizer|ThreadSanitizer)"
    r"|SUMMARY: \w*Sanitizer"
    r"|runtime error: "
)


def scan_logs(report_dir):
    """Return (log names scanned, [(log, line number, text)] findings)."""
    logs = sorted(name for name in os.listdir(report_dir) if name.endswith(".log"))
    findings = []
    for name in logs:
        with open(os.path.join(report_dir, name), encoding="utf-8", errors="replace") as log:
            for number, line in enumerate(log, 1):
                if FINDING.search(line):
                    findings.append((name, number, line.rstrip()))
    return logs, findings


def read_reports(report_dir):
    """{test name: passed | failed | skipped} merged from every gtest XML report in report_dir."""
    statuses = {}
    for name in os.listdir(report_dir):
        if name.endswith(".xml"):
            statuses.update(pr_gate.read_report(os.path.join(report_dir, name)))
    return statuses


def selected_tests(executables, build_dir, gtest_filter, timeout):
    """Names the job filter selects, over every executable."""
    names = set()
    for executable in executables:
        names.update(pr_gate.list_tests(executable, build_dir, gtest_filter, timeout))
    return names


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--build-dir", required=True)
    parser.add_argument("--report-dir", required=True)
    parser.add_argument("--gtest-filter", required=True, help="the filter pr_gate.py ran with")
    parser.add_argument("--platform", default="Linux", help="name for the job summary")
    parser.add_argument("--timeout", type=int, default=1800)
    parser.add_argument(
        "--summary",
        default=os.environ.get("GITHUB_STEP_SUMMARY"),
        help="file to append a Markdown summary to (default: $GITHUB_STEP_SUMMARY)",
    )
    args = parser.parse_args()

    try:
        executables, _unbuilt = pr_gate.gtest_executables(args.build_dir)
        selected = selected_tests(executables, args.build_dir, args.gtest_filter, args.timeout)
        logs, findings = scan_logs(args.report_dir)
        statuses = read_reports(args.report_dir)
    except (OSError, ValueError, pr_gate.subprocess.CalledProcessError) as error:
        print(f"FAIL: cannot read sanitizer inputs: {error}", file=sys.stderr)
        return 1
    if not logs:
        print(f"FAIL: no executable logs in {args.report_dir}", file=sys.stderr)
        return 1
    if not selected:
        print("FAIL: the job filter selects no test", file=sys.stderr)
        return 1

    not_run = sorted(test for test in selected if test not in statuses)
    skipped = sorted(test for test in selected if statuses.get(test) == "skipped")
    verdict = "FAIL" if findings or not_run or skipped else "PASS"

    print(f"Logs scanned: {len(logs)}")
    print(f"Sanitizer findings: {len(findings)}")
    for name, number, text in findings:
        print(f"  {name}:{number}: {text}")
    print(f"Selected tests: {len(selected)}")
    for test in sorted(selected):
        print(f"  selected: {test} ({statuses.get(test, 'not run')})")
    print(f"Selected tests that did not run: {len(not_run)}")
    for test in not_run:
        print(f"  not run: {test}")
    print(f"Selected tests reported skipped: {len(skipped)}")
    for test in skipped:
        print(f"  skipped: {test}")
    print(f"Result: {verdict}")

    if args.summary:
        lines = [
            f"## {args.platform} sanitizer findings",
            "",
            f"Result: **{verdict}**. Logs scanned: {len(logs)}. Sanitizer findings: {len(findings)}. "
            f"Selected tests: {len(selected)}. Not run: {len(not_run)}. Skipped: {len(skipped)}.",
            "",
        ]
        if findings:
            lines += ["### Findings", ""] + [f"- `{name}:{number}`: `{text}`" for name, number, text in findings] + [""]
        lines += ["### Selected tests", "", "| Test | Status |", "| --- | --- |"]
        lines += [f"| `{test}` | {statuses.get(test, 'not run')} |" for test in sorted(selected)]
        lines += [""]
        with open(args.summary, "a", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
    return 1 if verdict == "FAIL" else 0


if __name__ == "__main__":
    sys.exit(main())
