#!/usr/bin/env python3
"""Select the tests that run Directional's parallel component mode.

A test is selected when its TEST, TEST_F or TEST_P body sets
`parallelizeComponents = true`. The selection is read from the test sources,
so a new test that sets the flag is picked up without any change to the job.
A test that reaches the parallel path only through a helper function is not
selected; the test body must set the flag itself.

Writes two files:
  --filter-out  a gtest filter for the selected tests
  --known-out   the known-failure list restricted to the tests the filter runs,
                so pr_gate.py does not report unrun entries as stale

Exit status 0 on success; 1 when the inputs cannot be read or no test is selected.
"""

import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pr_gate  # noqa: E402  (same directory; reuses the CTest and gtest readers)

TEST_HEAD = re.compile(r"\b(TEST|TEST_F|TEST_P)\s*\(\s*(\w+)\s*,\s*(\w+)\s*\)")
PARALLEL_FLAG = re.compile(r"parallelizeComponents\s*=\s*true\b")


def body_span(text, head_end):
    """Text from the first '{' after a TEST head through its matching '}'."""
    start = text.find("{", head_end)
    if start < 0:
        return ""
    depth = 0
    for index in range(start, len(text)):
        if text[index] == "{":
            depth += 1
        elif text[index] == "}":
            depth -= 1
            if depth == 0:
                return text[start:index + 1]
    return text[start:]


def selected_patterns(tests_dir):
    """gtest patterns for every TEST body that sets parallelizeComponents = true."""
    patterns = []
    for name in sorted(os.listdir(tests_dir)):
        if not name.endswith(".cpp"):
            continue
        with open(os.path.join(tests_dir, name), encoding="utf-8", errors="replace") as source:
            text = source.read()
        for head in TEST_HEAD.finditer(text):
            if not PARALLEL_FLAG.search(body_span(text, head.end())):
                continue
            kind, suite, test = head.groups()
            # Parameterized tests are named Prefix/Suite.Test/Index.
            patterns.append(f"*/{suite}.{test}/*" if kind == "TEST_P" else f"{suite}.{test}")
    return sorted(set(patterns))


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--build-dir", required=True)
    parser.add_argument("--tests-dir", required=True)
    parser.add_argument("--known", required=True, help="full known-failure list")
    parser.add_argument("--filter-out", required=True)
    parser.add_argument("--known-out", required=True)
    parser.add_argument("--timeout", type=int, default=1800)
    args = parser.parse_args()

    patterns = selected_patterns(args.tests_dir)
    if not patterns:
        print("FAIL: no test body sets parallelizeComponents = true", file=sys.stderr)
        return 1
    gtest_filter = ":".join(patterns)

    try:
        known = pr_gate.load_known(args.known)
        executables, _unbuilt = pr_gate.gtest_executables(args.build_dir)
        listed = set()
        for executable in executables:
            listed.update(pr_gate.list_tests(executable, args.build_dir, gtest_filter, args.timeout))
    except (OSError, ValueError, pr_gate.subprocess.CalledProcessError) as error:
        print(f"FAIL: cannot read test inputs: {error}", file=sys.stderr)
        return 1
    if not listed:
        print("FAIL: the selection matches no built test", file=sys.stderr)
        return 1

    with open(args.filter_out, "w", encoding="utf-8") as handle:
        handle.write(gtest_filter + "\n")
    with open(args.known_out, "w", encoding="utf-8") as handle:
        handle.write("\n".join(name for name in known if name in listed) + "\n")
    print(f"Selected patterns: {len(patterns)}; built tests matched: {len(listed)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
