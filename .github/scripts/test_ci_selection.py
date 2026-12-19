#!/usr/bin/env python3
"""Checks of the test-budget selection in ci_selection.py. The foundation Linux job runs this file.

Each case writes a scratch git repository with a base commit and a head commit, the selection
files, and a fake CTest build of fake gtest executables. It runs the real `plan` and `expand`
commands on that repository, so the diff, the added-test detection and the budget guard are
checked together. Run the file alone with:

    python3 .github/scripts/test_ci_selection.py
"""

import os
import shutil
import subprocess
import sys
import tempfile
import unittest

SCRIPTS_DIR = os.path.dirname(os.path.abspath(__file__))
SELECTION = os.path.join(SCRIPTS_DIR, "ci_selection.py")
GIT = ["git", "-c", "user.name=ci", "-c", "user.email=ci@example.invalid"]

FAKE_EXECUTABLE = """#!{python}
import sys
sys.path.insert(0, {scripts!r})
import pr_gate

LISTING = {listing!r}
gtest_filter = "*"
for arg in sys.argv[1:]:
    if arg.startswith("--gtest_filter="):
        gtest_filter = arg[len("--gtest_filter="):]
if "--gtest_list_tests" not in sys.argv:
    sys.exit(0)
suites = {{}}
for name in LISTING:
    if pr_gate.gtest_filter_selects(name, gtest_filter):
        suite, _, test = name.partition(".")
        suites.setdefault(suite, []).append(test)
for suite, tests in suites.items():
    print(suite + ".")
    for test in tests:
        print("  " + test)
"""


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)


def git(root, *args):
    return subprocess.run([*GIT, *args], cwd=root, check=True, capture_output=True, text=True).stdout


def make_repo(root, tests, smoke, targeted, durations, base_files, head_files):
    """Write a base and a head commit, the selection files, and the fake build. Returns (base, head)."""
    git(root, "init", "-q")
    write(os.path.join(root, ".github/ci/smoke-selection.txt"), "# smoke\n" + "".join(f"{s}\n" for s in smoke))
    write(os.path.join(root, ".github/ci/targeted-map.txt"), "".join(f"{t}\n" for t in targeted))
    write(os.path.join(root, ".github/ci/test-durations.txt"),
          "".join(f"{name} {seconds} {seconds}\n" for name, seconds in durations.items()))
    for path, text in base_files.items():
        write(os.path.join(root, path), text)
    git(root, "add", "-A")
    git(root, "commit", "-q", "-m", "base")
    base = git(root, "rev-parse", "HEAD").strip()
    for path, text in head_files.items():
        write(os.path.join(root, path), text)
    git(root, "add", "-A")
    git(root, "commit", "-q", "-m", "head")
    head = git(root, "rev-parse", "HEAD").strip()
    # The build is untracked: it is written after the commits, so the diff does not see it.
    build, commands = os.path.join(root, "build"), []
    for exe, listing in tests.items():
        path = os.path.join(root, "bin", exe)
        write(path, FAKE_EXECUTABLE.format(python=sys.executable, scripts=SCRIPTS_DIR, listing=listing))
        os.chmod(path, 0o755)
        commands.append(f'add_test({exe}_all "{path}" "--gtest_filter=*")\n'
                        f'set_tests_properties({exe}_all PROPERTIES LABELS "contract-required")\n')
    write(os.path.join(build, "CTestTestfile.cmake"), "".join(commands))
    return base, head


def select(root, base, head, out, budget, script):
    """Run plan, then expand with one worker under the budget. Returns the expand process."""
    subprocess.run([sys.executable, script, "--root", root, "plan", "--base", base, "--head", head, "--out", out],
                   cwd=root, check=True, capture_output=True, text=True)
    return subprocess.run([sys.executable, script, "--root", root, "expand", "--out", out,
                           "--build-dir", os.path.join(root, "build"), "--budget-seconds", str(budget),
                           "--duration-column", "linux", "--jobs", "1", "--summary", ""],
                          cwd=root, capture_output=True, text=True)


class BudgetSelectionTest(unittest.TestCase):
    def setUp(self):
        self.work = tempfile.mkdtemp(prefix="ci_selection_test_")
        self.addCleanup(shutil.rmtree, self.work, True)

    def run_case(self, name, budget, script=SELECTION, **repo):
        """Return (kept tests, residual tests, selection report) for one repository."""
        root = os.path.join(self.work, name)
        os.makedirs(root)
        base, head = make_repo(root, **repo)
        out = os.path.join(self.work, name + "-out")
        run = select(root, base, head, out, budget, script)
        self.assertEqual(run.returncode, 0, run.stdout + run.stderr)
        with open(os.path.join(out, "selected-filter.txt"), encoding="utf-8") as handle:
            kept = [test for test in handle.read().strip().split(":") if test]
        with open(os.path.join(out, "residual.txt"), encoding="utf-8") as handle:
            residual = [line.split("\t")[0] for line in handle if line.strip()]
        with open(os.path.join(out, "selection-report.md"), encoding="utf-8") as handle:
            report = handle.read()
        return kept, residual, report

    def test_added_test_is_kept_ahead_of_an_older_measured_test(self):
        # Budget 210: smoke Old1 takes 100 s. New3 is unmeasured (30 s) and fits; Old2 (100 s) is cut.
        kept, residual, report = self.run_case(
            "added", budget=210, script=SELECTION,
            tests={"directional_alpha_tests": ["Alpha.Old1", "Alpha.Old2", "Alpha.New3"]},
            smoke=["directional_alpha_tests Alpha.Old1 # alpha smoke"],
            targeted=["tests/AlphaTests.cpp directional_alpha_tests Alpha.* # alpha test file"],
            durations={"Alpha.Old1": 100, "Alpha.Old2": 100},
            base_files={"tests/AlphaTests.cpp": "TEST(Alpha, Old1) {}\nTEST(Alpha, Old2) {}\n"},
            head_files={"tests/AlphaTests.cpp": "TEST(Alpha, Old1) {}\nTEST(Alpha, Old2) {}\nTEST(Alpha, New3) {}\n"})
        self.assertEqual(sorted(kept), ["Alpha.New3", "Alpha.Old1"])
        self.assertEqual(residual, ["Alpha.Old2"])
        self.assertIn("direct: added by this push in tests/AlphaTests.cpp", report)

    def test_tests_of_a_changed_test_file_are_kept(self):
        # Budget 150: each test takes 100 s. The test file's Own1 is kept; the header's Shared1 is cut.
        kept, residual, _ = self.run_case(
            "changed", budget=150, script=SELECTION,
            tests={"directional_beta_tests": ["Beta.Shared1", "Beta.Own1"]},
            smoke=[],
            targeted=["include/beta.h directional_beta_tests Beta.Shared* # beta public contract",
                      "tests/BetaTests.cpp directional_beta_tests Beta.Own* # beta test file"],
            durations={"Beta.Shared1": 100, "Beta.Own1": 100},
            base_files={"include/beta.h": "// v1\n", "tests/BetaSharedTests.cpp": "TEST(Beta, Shared1) {}\n",
                        "tests/BetaTests.cpp": "TEST(Beta, Own1) {}\n"},
            head_files={"include/beta.h": "// v2\n", "tests/BetaTests.cpp": "TEST(Beta, Own1) {}\n// edited\n"})
        self.assertEqual(kept, ["Beta.Own1"])
        self.assertEqual(residual, ["Beta.Shared1"])

    def test_smoke_is_kept_and_the_report_names_direct_tests_over_the_budget(self):
        # Smoke Smoke1 (500 s) is kept over the 100 s budget. Own2 (200 s) is the only direct test and is cut.
        kept, residual, report = self.run_case(
            "smoke", budget=100, script=SELECTION,
            tests={"directional_alpha_tests": ["Alpha.Smoke1", "Alpha.Own2"]},
            smoke=["directional_alpha_tests Alpha.Smoke1 # alpha smoke"],
            targeted=["tests/AlphaTests.cpp directional_alpha_tests Alpha.Own* # alpha test file"],
            durations={"Alpha.Smoke1": 500, "Alpha.Own2": 200},
            base_files={"tests/AlphaTests.cpp": "TEST(Alpha, Own2) {}\n"},
            head_files={"tests/AlphaTests.cpp": "TEST(Alpha, Own2) {}\n// edited\n"})
        self.assertEqual(kept, ["Alpha.Smoke1"])
        self.assertEqual(residual, ["Alpha.Own2"])
        self.assertIn("DIRECT TESTS ALONE EXCEED THE BUDGET", report)

    def test_selection_does_not_depend_on_map_or_listing_order(self):
        # The same push, with the map lines and the executable's listing reversed, keeps the same tests.
        repo = dict(
            smoke=[],
            durations={"Beta.Shared1": 100, "Beta.Own1": 100},
            base_files={"include/beta.h": "// v1\n", "tests/BetaSharedTests.cpp": "TEST(Beta, Shared1) {}\n",
                        "tests/BetaTests.cpp": "TEST(Beta, Own1) {}\n"},
            head_files={"include/beta.h": "// v2\n", "tests/BetaTests.cpp": "TEST(Beta, Own1) {}\n// edited\n"})
        map_lines = ["include/beta.h directional_beta_tests Beta.Shared* # beta public contract",
                     "tests/BetaTests.cpp directional_beta_tests Beta.Own* # beta test file"]
        first = self.run_case("order-forward", budget=150, script=SELECTION,
                              tests={"directional_beta_tests": ["Beta.Shared1", "Beta.Own1"]},
                              targeted=map_lines, **repo)
        second = self.run_case("order-reversed", budget=150, script=SELECTION,
                               tests={"directional_beta_tests": ["Beta.Own1", "Beta.Shared1"]},
                               targeted=list(reversed(map_lines)), **repo)
        self.assertEqual(first[:2], second[:2])
        self.assertEqual(first[0], ["Beta.Own1"])

    def test_added_test_outside_every_map_entry_is_reported(self):
        kept, _, report = self.run_case(
            "orphan", budget=1000, script=SELECTION,
            tests={"directional_alpha_tests": ["Alpha.Own1", "Alpha.Orphan"]},
            smoke=[],
            targeted=["tests/AlphaTests.cpp directional_alpha_tests Alpha.Own* # alpha test file"],
            durations={},
            base_files={"tests/AlphaTests.cpp": "TEST(Alpha, Own1) {}\n"},
            head_files={"tests/AlphaTests.cpp": "TEST(Alpha, Own1) {}\nTEST(Alpha, Orphan) {}\n"})
        self.assertEqual(kept, ["Alpha.Own1"])
        self.assertIn("ADDED TEST NOT SELECTED: `Alpha.Orphan` (tests/AlphaTests.cpp)", report)

    def test_edited_test_is_kept_ahead_of_an_unchanged_test_in_the_same_file(self):
        # Budget 110: Zeta is edited, Beta is not. Beta sorts first by name, so only the edit gets it in.
        kept, residual, _ = self.run_case(
            "edited", budget=110, script=SELECTION,
            tests={"directional_alpha_tests": ["Alpha.Beta", "Alpha.Zeta"]},
            smoke=[],
            targeted=["tests/AlphaTests.cpp directional_alpha_tests Alpha.* # alpha test file"],
            durations={"Alpha.Beta": 100, "Alpha.Zeta": 100},
            base_files={"tests/AlphaTests.cpp": "TEST(Alpha, Beta) {}\nTEST(Alpha, Zeta) {}\n"},
            head_files={"tests/AlphaTests.cpp": "TEST(Alpha, Beta) {}\nTEST(Alpha, Zeta) {\n  // edited\n}\n"})
        self.assertEqual(kept, ["Alpha.Zeta"])
        self.assertEqual(residual, ["Alpha.Beta"])

    def test_parameterized_instance_matches_its_added_test(self):
        # Budget 110: the new instance (30 s, unmeasured) is kept first; the measured Old1 (100 s) is cut.
        kept, residual, report = self.run_case(
            "parameterized", budget=110, script=SELECTION,
            tests={"directional_alpha_tests": ["Alpha.Old1", "Prefix/Alpha.Param/0"]},
            smoke=[],
            targeted=["tests/AlphaTests.cpp directional_alpha_tests *Alpha.* # alpha test file"],
            durations={"Alpha.Old1": 100},
            base_files={"tests/AlphaTests.cpp": "TEST(Alpha, Old1) {}\n"},
            head_files={"tests/AlphaTests.cpp": "TEST(Alpha, Old1) {}\nTEST_P(Alpha, Param) {}\n"})
        self.assertEqual(kept, ["Prefix/Alpha.Param/0"])
        self.assertEqual(residual, ["Alpha.Old1"])
        self.assertIn("direct: added by this push in tests/AlphaTests.cpp", report)


if __name__ == "__main__":
    unittest.main(verbosity=2)
