#!/usr/bin/env python3
"""Sanitizer judge: fail on any sanitizer finding in the gate's executable logs.

Run after pr_gate.py has written its per-executable logs to --report-dir. The
scan reads every log, whatever the test statuses say, so a finding fails the
job even inside a test that is a known failure. LeakSanitizer and recovering
reports print without a crash, so the logs are the only evidence of them.

The report also names every test the job did not select (by --gtest-filter)
and every test that reported skipped. Exit status 0 means no finding and at
least one log was scanned; 1 means a finding or unusable inputs.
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


def skipped_tests(report_dir):
    """Names that any gtest XML report in report_dir marks as skipped."""
    names = set()
    for name in os.listdir(report_dir):
        if name.endswith(".xml"):
            report = pr_gate.read_report(os.path.join(report_dir, name))
            names.update(test for test, status in report.items() if status == "skipped")
    return names


def not_selected_tests(executables, build_dir, gtest_filter, timeout):
    """(tests, executables) the job filter does not select.

    tests: names each executable has that the filter does not select.
    executables: executables whose selection is empty, so the job runs none of them.
    """
    names, skipped_executables = set(), []
    for executable in executables:
        everything = set(pr_gate.list_tests(executable, build_dir, "*", timeout))
        selected = set(pr_gate.list_tests(executable, build_dir, gtest_filter, timeout))
        names.update(everything - selected)
        if not selected:
            skipped_executables.append(os.path.basename(executable))
    return names, skipped_executables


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
        logs, findings = scan_logs(args.report_dir)
        skipped = skipped_tests(args.report_dir)
        not_selected, skipped_executables = not_selected_tests(
            executables, args.build_dir, args.gtest_filter, args.timeout)
    except (OSError, ValueError, pr_gate.subprocess.CalledProcessError) as error:
        print(f"FAIL: cannot read sanitizer inputs: {error}", file=sys.stderr)
        return 1
    if not logs:
        print(f"FAIL: no executable logs in {args.report_dir}", file=sys.stderr)
        return 1

    verdict = "FAIL" if findings else "PASS"
    print(f"Logs scanned: {len(logs)}")
    print(f"Sanitizer findings: {len(findings)}")
    for name, number, text in findings:
        print(f"  {name}:{number}: {text}")
    print(f"Executables with no selected test: {len(skipped_executables)}")
    for name in sorted(skipped_executables):
        print(f"  executable not run: {name}")
    print(f"Tests not selected by the job filter: {len(not_selected)}")
    for test in sorted(not_selected):
        print(f"  not selected: {test}")
    print(f"Tests reported skipped: {len(skipped)}")
    for test in sorted(skipped):
        print(f"  skipped: {test}")
    print(f"Result: {verdict}")

    if args.summary:
        lines = [
            f"## {args.platform} sanitizer findings",
            "",
            f"Result: **{verdict}**. Logs scanned: {len(logs)}. Sanitizer findings: {len(findings)}.",
            "",
        ]
        if findings:
            lines += ["### Findings", ""] + [f"- `{name}:{number}`: `{text}`" for name, number, text in findings] + [""]
        lines += [
            "<details><summary>Executables with no selected test</summary>",
            "",
        ] + [f"- {name}" for name in sorted(skipped_executables)] + ["", "</details>", ""]
        lines += [
            "<details><summary>Tests not selected by the job filter</summary>",
            "",
        ] + [f"- {test}" for test in sorted(not_selected)] + ["", "</details>", ""]
        lines += [
            "<details><summary>Tests reported skipped</summary>",
            "",
        ] + [f"- {test}" for test in sorted(skipped)] + ["", "</details>", ""]
        with open(args.summary, "a", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
    return 1 if findings else 0


if __name__ == "__main__":
    sys.exit(main())
