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
sys.path.insert(0, SCRIPTS_DIR)
import ci_selection as selection  # noqa: E402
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
        self.stdout = run.stdout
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

    def required_case(self, name, budget, targeted_lines, durations):
        """Two tests selected by one changed header; only one of them fits the budget."""
        return self.run_case(
            name, budget=budget, script=SELECTION,
            tests={"directional_alpha_tests": ["Alpha.Ordinary", "Zeta.Witness"]},
            smoke=[], targeted=targeted_lines, durations=durations,
            base_files={"include/gamma.h": "// v1\n"}, head_files={"include/gamma.h": "// v2\n"})

    def test_required_test_is_kept_ahead_of_an_ordinary_test_that_sorts_earlier(self):
        # Budget 110: both tests cost 100 s, so only one fits. Alpha.Ordinary sorts first; the marked Zeta.Witness wins.
        kept, residual, _ = self.required_case(
            "required", budget=110,
            targeted_lines=["include/gamma.h directional_alpha_tests Alpha.Ordinary # ordinary contract test",
                            "include/gamma.h directional_alpha_tests Zeta.Witness required # end-to-end witness"],
            durations={"Alpha.Ordinary": 100, "Zeta.Witness": 100})
        self.assertEqual(kept, ["Zeta.Witness"])
        self.assertEqual(residual, ["Alpha.Ordinary"])

    def test_map_without_a_marker_keeps_the_name_order(self):
        # The same push and budget with no marker: the name order alone decides, so Alpha.Ordinary is kept.
        kept, residual, _ = self.required_case(
            "unmarked", budget=110,
            targeted_lines=["include/gamma.h directional_alpha_tests Alpha.Ordinary # ordinary contract test",
                            "include/gamma.h directional_alpha_tests Zeta.Witness # end-to-end witness"],
            durations={"Alpha.Ordinary": 100, "Zeta.Witness": 100})
        self.assertEqual(kept, ["Alpha.Ordinary"])
        self.assertEqual(residual, ["Zeta.Witness"])

    def test_required_test_that_does_not_fit_is_named_and_not_called_a_direct_test(self):
        # Budget 50: the marked Zeta.Witness (100 s) cannot fit. It is named apart from the general residual list.
        kept, residual, report = self.required_case(
            "required-cut", budget=50,
            targeted_lines=["include/gamma.h directional_alpha_tests Zeta.Witness required # end-to-end witness"],
            durations={"Zeta.Witness": 100})
        self.assertEqual(kept, [])
        self.assertEqual(residual, ["Zeta.Witness"])
        self.assertIn("REQUIRED TEST NOT RUN: `Zeta.Witness` (directional_alpha_tests)", report)
        self.assertIn("::warning title=Required test not run::Zeta.Witness (directional_alpha_tests)", self.stdout)
        self.assertNotIn("Tests the push adds or changes", report)
        self.assertNotIn("direct: added", report)

    def check_map(self, name, targeted):
        """Run `check` on a repository whose map holds the given lines and one tracked header."""
        root = os.path.join(self.work, name)
        os.makedirs(root)
        make_repo(root, tests={"directional_alpha_tests": ["Alpha.One"]}, smoke=[], targeted=targeted,
                  durations={}, base_files={"include/gamma.h": "// v1\n"}, head_files={"include/gamma.h": "// v2\n"})
        return subprocess.run([sys.executable, SELECTION, "--root", root, "check"],
                              cwd=root, capture_output=True, text=True)

    def test_marker_is_checked_and_a_misspelled_or_misplaced_one_fails_check(self):
        valid = self.check_map("valid", ["include/gamma.h directional_alpha_tests Alpha.* required # witness"])
        self.assertEqual(valid.returncode, 0, valid.stdout + valid.stderr)
        for name, line, message in [
                ("misspelled", "include/gamma.h directional_alpha_tests Alpha.* requried # typo", "unknown marker 'requried'"),
                ("dash", "include/gamma.h - Alpha.* required # a '-' entry runs no test", "cannot be 'required'"),
                ("extra", "include/gamma.h directional_alpha_tests Alpha.* required extra # too many fields",
                 "expected 3 or 4 fields")]:
            run = self.check_map(name, [line])
            self.assertEqual(run.returncode, 1, name + run.stdout + run.stderr)
            self.assertIn(message, run.stdout + run.stderr)


class DurationsRefreshTest(unittest.TestCase):
    """The durations command: the largest time per test and platform, and '-' for an unmeasured column."""

    SHAS = {"101": "a" * 40, "102": "b" * 40, "201": "c" * 40}

    def setUp(self):
        self.work = tempfile.mkdtemp(prefix="ci_durations_test_")
        self.addCleanup(shutil.rmtree, self.work, True)
        self.root = os.path.join(self.work, "root")
        self.downloads = os.path.join(self.work, "downloads")
        self.durations = os.path.join(self.root, ".github/ci/test-durations.txt")

    def use_sources(self, *sources):
        """Write a durations file whose header names the given (platform, run id) source runs."""
        write(self.durations, "".join(f"# source {platform} {run} {self.SHAS[run]}\n" for platform, run in sources))

    def write_report(self, platform, run, cases):
        """cases: (classname, name, seconds, failed) for one gtest executable's report."""
        body = "".join(
            f'  <testcase name="{name}" classname="{suite}" time="{seconds}">'
            + ('<failure message="known"/>' if failed else "") + "</testcase>\n"
            for suite, name, seconds, failed in cases)
        write(os.path.join(self.downloads, platform, run, "gtest", "directional_tests.xml"),
              '<?xml version="1.0"?>\n<testsuites>\n' + body + "</testsuites>\n")

    def refresh(self):
        return subprocess.run([sys.executable, SELECTION, "--root", self.root, "durations", "--dir", self.downloads],
                              capture_output=True, text=True)

    def read_durations(self):
        with open(self.durations, encoding="utf-8") as handle:
            return handle.read()

    def body(self):
        return [line for line in self.read_durations().splitlines() if line.strip() and not line.startswith("#")]

    def test_largest_time_per_platform_and_dash_for_an_unmeasured_column(self):
        self.use_sources(("linux", "101"), ("linux", "102"), ("macos", "201"))
        self.write_report("linux", "101", [("A", "One", "0.5", False), ("A", "Two", "2.0", False)])
        self.write_report("linux", "102", [("A", "One", "0.7", True), ("B", "Only", "1.0", False)])
        self.write_report("macos", "201", [("A", "One", "0.4", False), ("C", "MacOnly", "3.0", False)])
        run = self.refresh()
        self.assertEqual(run.returncode, 0, run.stdout + run.stderr)
        self.assertEqual(self.body(), ["A.One 0.700 0.400", "A.Two 2.000 -", "B.Only 1.000 -", "C.MacOnly - 3.000"])
        sources = [line.split() for line in self.read_durations().splitlines() if line.startswith("# source ")]
        self.assertEqual(sources, [["#", "source", "linux", "101", self.SHAS["101"]],
                                   ["#", "source", "linux", "102", self.SHAS["102"]],
                                   ["#", "source", "macos", "201", self.SHAS["201"]]])

    def test_the_budget_reader_treats_a_dash_as_unmeasured(self):
        self.use_sources(("linux", "101"), ("macos", "201"))
        self.write_report("linux", "101", [("A", "Two", "2.0", False)])
        self.write_report("macos", "201", [("C", "MacOnly", "3.0", False)])
        self.assertEqual(self.refresh().returncode, 0)
        self.assertEqual(selection.load_durations(self.durations, "linux"), {"A.Two": 2.0})
        self.assertEqual(selection.load_durations(self.durations, "macos"), {"C.MacOnly": 3.0})

    def test_a_source_run_without_reports_fails_and_leaves_the_file_unchanged(self):
        self.use_sources(("linux", "101"), ("macos", "201"))
        self.write_report("linux", "101", [("A", "Two", "2.0", False)])
        before = self.read_durations()
        run = self.refresh()
        self.assertEqual(run.returncode, 1)
        self.assertIn("no gtest reports for macos run 201", run.stdout + run.stderr)
        self.assertEqual(self.read_durations(), before)

    def test_regenerating_from_the_same_reports_gives_the_same_file(self):
        self.use_sources(("linux", "101"), ("macos", "201"))
        self.write_report("linux", "101", [("A", "Two", "2.0", False)])
        self.write_report("macos", "201", [("C", "MacOnly", "3.0", False)])
        self.assertEqual(self.refresh().returncode, 0)
        first = self.read_durations()
        self.assertEqual(self.refresh().returncode, 0)
        self.assertEqual(self.read_durations(), first)

    def test_a_file_without_source_lines_is_refused(self):
        write(self.durations, "A.One 1.000 -\n")
        run = self.refresh()
        self.assertEqual(run.returncode, 1)
        self.assertIn("names no source run", run.stdout + run.stderr)


SUITE_TEST_FILE = """#include <gtest/gtest.h>
TEST(Alpha, One) {}
TEST(Beta, Two) {}
TEST_P(Gamma,
       Case) {}
INSTANTIATE_TEST_SUITE_P(Prefix, Gamma, ::testing::Values(1));
"""


class SuiteCoverageCheckTest(unittest.TestCase):
    """`check` fails when a mapped test file defines a suite that none of its map entries selects."""

    def setUp(self):
        self.root = tempfile.mkdtemp(prefix="ci_check_test_")
        self.addCleanup(shutil.rmtree, self.root, True)

    def check(self, map_lines):
        write(os.path.join(self.root, selection.MAP_FILE), "".join(f"{line}\n" for line in map_lines))
        write(os.path.join(self.root, "tests/Sample.cpp"), SUITE_TEST_FILE)
        git(self.root, "init", "-q")
        git(self.root, "add", "-A")
        return subprocess.run([sys.executable, SELECTION, "--root", self.root, "check"],
                              cwd=self.root, capture_output=True, text=True)

    def test_every_suite_selected_by_the_file_entries_passes(self):
        run = self.check(["tests/Sample.cpp directional_a Alpha.* # first entry",
                          "tests/Sample.cpp directional_b Beta.*:Prefix/Gamma.* # second entry"])
        self.assertEqual(run.returncode, 0, run.stdout + run.stderr)

    def test_suite_without_an_entry_fails_and_names_file_and_suite(self):
        run = self.check(["tests/Sample.cpp directional_a Alpha.*:Prefix/Gamma.* # misses Beta"])
        self.assertEqual(run.returncode, 1, run.stdout + run.stderr)
        self.assertIn("UNSELECTED SUITE: Beta is defined in tests/Sample.cpp", run.stdout)
        self.assertNotIn("UNSELECTED SUITE: Alpha", run.stdout)

    def test_parameterized_suite_is_named_by_its_instantiation_prefix(self):
        run = self.check(["tests/Sample.cpp directional_a Alpha.*:Beta.*:Gamma.* # Gamma lacks its prefix"])
        self.assertEqual(run.returncode, 1, run.stdout + run.stderr)
        self.assertIn("UNSELECTED SUITE: Gamma is defined in tests/Sample.cpp", run.stdout)

    def test_suite_removed_by_a_negative_pattern_fails(self):
        run = self.check(["tests/Sample.cpp directional_a Alpha.*:Beta.*:Prefix/Gamma.*-Beta.* # Beta excluded"])
        self.assertEqual(run.returncode, 1, run.stdout + run.stderr)
        self.assertIn("UNSELECTED SUITE: Beta is defined in tests/Sample.cpp", run.stdout)

    def test_file_whose_entries_are_all_dashes_is_exempt(self):
        run = self.check(["tests/Sample.cpp - - # historical, not built"])
        self.assertEqual(run.returncode, 0, run.stdout + run.stderr)


if __name__ == "__main__":
    unittest.main(verbosity=2)
