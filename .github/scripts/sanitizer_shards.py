#!/usr/bin/env python3
"""Shard support for the sanitizer job: list the tests once, then merge shard reports.

list   Writes, per test executable, every test it has (all/) and every test the
       gate filter selects (selected/). Gtest does not shard --gtest_list_tests,
       so these lists come from an unsharded listing, made once in the build job.

merge  Reads the gtest XML reports and logs that the shard jobs wrote to one
       directory and judges the union exactly as pr_gate.py judges one run:
       pr_gate.evaluate applies the known-failure ratchet once, over all tests.
       Additionally it fails on:
         * any expected test that no shard reported (a shard that crashed, timed
           out or never ran);
         * any sanitizer report in any log (see sanitizer_gate.scan_logs).
       It names the executables and tests the filter does not select.

Exit status 0 means the union passes; 1 means a problem or unusable input.
"""

import argparse
import glob
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pr_gate  # noqa: E402
import sanitizer_gate  # noqa: E402


def write_lists(build_dir, out_dir, gtest_filter, timeout):
    executables, _unbuilt = pr_gate.gtest_executables(build_dir)
    if not executables:
        raise ValueError("CTest registers no gtest executables")
    for sub in ("all", "selected"):
        os.makedirs(os.path.join(out_dir, sub), exist_ok=True)
    for executable in executables:
        name = os.path.basename(executable)
        everything = pr_gate.list_tests(executable, build_dir, "*", timeout)
        selected = pr_gate.list_tests(executable, build_dir, gtest_filter, timeout)
        for sub, names in (("all", everything), ("selected", selected)):
            with open(os.path.join(out_dir, sub, f"{name}.txt"), "w", encoding="utf-8") as handle:
                handle.write("\n".join(names) + ("\n" if names else ""))
        print(f"{name}: {len(everything)} tests, {len(selected)} selected")
    return executables


def read_names(path):
    with open(path, encoding="utf-8") as handle:
        return [line.strip() for line in handle if line.strip()]


def merge(args):
    selected_dir = os.path.join(args.lists_dir, "selected")
    all_dir = os.path.join(args.lists_dir, "all")
    executables = sorted(os.path.basename(p)[:-4] for p in glob.glob(os.path.join(selected_dir, "*.txt")))
    if not executables:
        print(f"FAIL: no selected lists in {selected_dir}", file=sys.stderr)
        return 1

    known = pr_gate.load_known(args.known)
    results, problems, not_selected, skipped_executables = {}, [], set(), []
    owner = {}
    for name in executables:
        expected = read_names(os.path.join(selected_dir, f"{name}.txt"))
        everything = set(read_names(os.path.join(all_dir, f"{name}.txt")))
        not_selected.update(everything - set(expected))
        if not expected:
            skipped_executables.append(name)
        reported = {}
        # A shard writes <name>.<index>.xml; an unsharded run writes <name>.xml.
        xml_paths = glob.glob(os.path.join(args.report_dir, f"{name}.xml"))
        xml_paths += glob.glob(os.path.join(args.report_dir, f"{name}.*.xml"))
        for xml_path in sorted(xml_paths):
            try:
                shard = pr_gate.read_report(xml_path)
            except Exception as error:  # a truncated report is a failed shard
                problems.append(f"UNREADABLE SHARD REPORT: {os.path.basename(xml_path)} ({error})")
                continue
            for test, status in shard.items():
                if test in reported:
                    problems.append(f"DUPLICATE RESULT across shards of {name}: {test}")
                reported[test] = status
        for test in expected:
            if test in owner and owner[test] != name:
                problems.append(f"DUPLICATE TEST NAME across executables: {test}")
            owner[test] = name
            if test in reported:
                results[test] = reported[test]
            else:
                results[test] = "not run"
                problems.append(f"NOT RUN, no shard reported it ({name}): {test}")
        for test in reported:
            if test not in expected:
                problems.append(f"UNEXPECTED RESULT, not in the selected list ({name}): {test}")

    ratchet_problems, known_failing, counts = pr_gate.evaluate(results, known)
    problems += ratchet_problems

    logs, findings = sanitizer_gate.scan_logs(args.report_dir)
    if not logs:
        problems.append(f"NO LOGS: no shard log in {args.report_dir}")
    for log, number, text in findings:
        problems.append(f"SANITIZER FINDING in {log}:{number}: {text}")

    verdict = "FAIL" if problems else "PASS"
    print(f"Executables: {len(executables)}; shard logs: {len(logs)}")
    print(f"Tests judged: {len(results)}")
    print(f"Passed: {counts['passed']}")
    print(f"Known failures (listed, still failing): {counts['known_failing']}")
    print(f"Sanitizer findings: {len(findings)}")
    print(f"Executables with no selected test: {len(skipped_executables)}")
    for name in sorted(skipped_executables):
        print(f"  executable not run: {name}")
    print(f"Tests not selected by the job filter: {len(not_selected)}")
    for test in sorted(not_selected):
        print(f"  not selected: {test}")
    for problem in problems:
        print(problem)
    print(f"Result: {verdict}")

    if args.summary:
        lines = [
            f"## {args.platform} sharded sanitizer run",
            "",
            f"Result: **{verdict}**. Tests judged: {len(results)}. Passed: {counts['passed']}. "
            f"Known failures: {counts['known_failing']}. Sanitizer findings: {len(findings)}.",
            "",
        ]
        if problems:
            lines += ["### Problems", ""] + [f"- {p}" for p in problems] + [""]
        lines += ["<details><summary>Executables with no selected test</summary>", ""]
        lines += [f"- {name}" for name in sorted(skipped_executables)] + ["", "</details>", ""]
        lines += ["<details><summary>Tests not selected by the job filter</summary>", ""]
        lines += [f"- {test}" for test in sorted(not_selected)] + ["", "</details>", ""]
        with open(args.summary, "a", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
    return 1 if problems else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = parser.add_subparsers(dest="command", required=True)

    listing = sub.add_parser("list")
    listing.add_argument("--build-dir", required=True)
    listing.add_argument("--out-dir", required=True)
    listing.add_argument("--gtest-filter", required=True)
    listing.add_argument("--timeout", type=int, default=1800)

    merging = sub.add_parser("merge")
    merging.add_argument("--lists-dir", required=True)
    merging.add_argument("--report-dir", required=True)
    merging.add_argument("--known", required=True)
    merging.add_argument("--platform", default="Linux")
    merging.add_argument(
        "--summary",
        default=os.environ.get("GITHUB_STEP_SUMMARY"),
        help="file to append a Markdown summary to (default: $GITHUB_STEP_SUMMARY)",
    )

    args = parser.parse_args()
    try:
        if args.command == "list":
            write_lists(args.build_dir, args.out_dir, args.gtest_filter, args.timeout)
            return 0
        return merge(args)
    except (OSError, ValueError, pr_gate.subprocess.CalledProcessError) as error:
        print(f"FAIL: cannot read sanitizer shard inputs: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
