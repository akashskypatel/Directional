#!/usr/bin/env python3
"""Check that every Directional project translation unit carries the contraction policy.

Reads compile_commands.json from a configured build directory (CMAKE_EXPORT_COMPILE_COMMANDS
is ON in CMakeLists.txt). A unit is a project unit unless it is under external/. The policy
is declared in cmake/DirectionalFloatingPoint.cmake:

  GCC, Clang and AppleClang   -ffp-contract=off, with no other -ffp-contract= value and no
                              fast-math option
  MSVC (cl, clang-cl)         /fp:precise, with no other /fp: option

A unit that lacks the declared flag, or carries a conflicting one, fails the check. The
output names the target and the unit. An excerpt of each target's flags is printed as evidence.
Exit status: 0 when every project unit passes and at least one unit was checked, else 1.

Usage: check_fp_contraction_policy.py --build-dir <dir>
"""

import argparse
import json
import os
import re
import shlex
import sys
from collections import OrderedDict

REPO_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
THIRD_PARTY_PREFIX = "external/"
GNU_LIKE_FLAG = "-ffp-contract=off"
GNU_LIKE_CONFLICT = re.compile(
    r"^-ffp-contract=(on|fast|fast-honor-pragmas)$|^-ffast-math$|^-Ofast$|^-funsafe-math-optimizations$"
)
MSVC_FLAG = "/fp:precise"
MSVC_DRIVERS = {"cl", "cl.exe", "clang-cl", "clang-cl.exe"}


def relative_path(entry):
    path = os.path.normpath(os.path.join(entry.get("directory", ""), entry["file"]))
    return os.path.relpath(path, REPO_ROOT).replace(os.sep, "/")


def tokens_of(entry):
    if "arguments" in entry:
        return list(entry["arguments"])
    return shlex.split(entry["command"])


def target_of(entry):
    match = re.search(r"CMakeFiles/([^/]+)\.dir/", entry.get("output", ""))
    return match.group(1) if match else "(no target)"


def check_unit(tokens):
    """Return (ok, excerpt, problem) for one compile command."""
    is_msvc = os.path.basename(tokens[0]).lower() in MSVC_DRIVERS
    if is_msvc:
        fp_tokens = [t for t in tokens if re.match(r"^[/-]fp:", t, re.IGNORECASE)]
        excerpt = " ".join(fp_tokens) or "(none)"
        if not fp_tokens or any(t.lower() != MSVC_FLAG for t in fp_tokens):
            return False, excerpt, f"needs {MSVC_FLAG} and no other /fp: option"
        return True, excerpt, None
    contract = [t for t in tokens if t.startswith("-ffp-contract=")]
    excerpt = " ".join(t for t in tokens if t == GNU_LIKE_FLAG or t.startswith("-ffp-contract=")) or "(none)"
    conflicts = [t for t in tokens if GNU_LIKE_CONFLICT.match(t) and t != GNU_LIKE_FLAG]
    if GNU_LIKE_FLAG not in tokens:
        return False, excerpt, f"missing {GNU_LIKE_FLAG}"
    if conflicts or any(t != GNU_LIKE_FLAG for t in contract):
        return False, excerpt, f"conflicting flags: {' '.join(conflicts or contract)}"
    return True, excerpt, None


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[1])
    parser.add_argument("--build-dir", required=True, help="configured build directory")
    args = parser.parse_args()

    database_path = os.path.join(args.build_dir, "compile_commands.json")
    with open(database_path, encoding="utf-8") as handle:
        database = json.load(handle)

    checked = 0
    failures = []
    excerpts = OrderedDict()
    for entry in database:
        rel = relative_path(entry)
        if rel.startswith(THIRD_PARTY_PREFIX):
            continue
        checked += 1
        ok, excerpt, problem = check_unit(tokens_of(entry))
        target = target_of(entry)
        excerpts.setdefault(target, [0, excerpt])
        excerpts[target][0] += 1
        if not ok:
            failures.append(f"{target}: {rel}: {problem}")

    if checked == 0:
        print(f"FAIL: no project translation units in {database_path}")
        return 1
    print("Floating-point contraction policy, per target (units checked, flags of the first unit):")
    for target, (count, excerpt) in excerpts.items():
        print(f"  {target}: {count} units; {excerpt}")
    if failures:
        print(f"FAIL: {len(failures)} of {checked} project units lack the policy:")
        for line in failures:
            print(f"  {line}")
        return 1
    print(f"PASS: {checked} project units carry the policy.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
