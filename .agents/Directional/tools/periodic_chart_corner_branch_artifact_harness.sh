#!/usr/bin/env bash
set -euo pipefail
[[ $# == 1 && $1 == --execute ]]
exec > >(tee "$RUNNER_TEMP/$TURN_ID.log") 2>&1
python3 - <<'PY'
import csv
import hashlib
import json
import math
import os
from pathlib import Path, PurePosixPath
import re
import shutil
import stat
import subprocess
import tarfile
import zipfile


REPOSITORY = "akashskypatel/Directional"
TURN = "M6-CP3-TB-EXEC-264"
SOURCE = "18318400fc5cb56bfec125c543a4785f467d8902"
PRIOR_SOURCE = "399628cae1df787366085f99e317dd65390d9cd0"
BINARIES = ('directional_compiled_api_tests', 'directional_surface_cell_completion_tests', 'directional_surface_cell_producer_tests')
PACKAGE = {
    "id": 16827739495,
    "run": 49428641348,
    "size": 43563013,
    "sha256": "5623d20f4406aeff8d622e9d2bae0e78f9dfd34ff8fed3b5e6e2bad027862594",
    "manifest": "9970843ed47968e87a40ae9a38212a9b7acbfb3b884a9d0e16fe4d8e5936cb60",
    "entries": 25
}
PRIOR = {
    "id": 16809306343,
    "run": 49388812328,
    "size": 954977,
    "sha256": "ff46080466812030bc6231a68f117080da56721f91347d938dccd21b2a2af66b",
    "manifest": "0ea64c74c3204f7fa3dbfa526cc478df237d2018ca8e143705c743f7aa74f8b1",
    "entries": 545
}
ARCHIVE_SHA256 = "b52994c5ca2ce6f2b4fddd7f87773a9bcca616c35c6357361c35a1784c4e6322"
PRIOR_SELECTOR_SHA256 = "87aac80473abb671afd05bcf0e0d1744471230235d73e633e657e84f86ffb165"
SELECTOR_SHA256 = "532cc40104dfa1e5ef554f553e279bf54c1e06238fb4b81c7de5ae1e95e46462"
INHERITANCE_SHA256 = "e3188b2570300fc0f75f42b4fab74e9ed9b1ea6bce790f18d7845856e4e4177d"
ORDERED_INHERITANCE_SHA256 = "a4713e1ff2a9a28581f159d9039acf93202291f018893534ec20c2a69bc01c78"
PAYLOAD = "turn-payloads/periodic-chart-corner-branch/"
FROZEN_FILES = {
    "turn-payloads/periodic-chart-corner-branch/periodic-chart-corner-branch.patch": "33ebe46f7a3d7a2b28a96c08f2b7b664ac1685d8e3c9e0053df4df4e279e55c1",
    "turn-payloads/periodic-chart-corner-branch/periodic_chart_corner_branch_selector.tsv": "532cc40104dfa1e5ef554f553e279bf54c1e06238fb4b81c7de5ae1e95e46462",
    "turn-payloads/periodic-chart-corner-branch/periodic_chart_corner_branch_inherited_results.json": "e3188b2570300fc0f75f42b4fab74e9ed9b1ea6bce790f18d7845856e4e4177d",
    "turn-payloads/periodic-chart-side-branch/periodic_chart_side_branch_selector.tsv": "87aac80473abb671afd05bcf0e0d1744471230235d73e633e657e84f86ffb165",
    "Architecture_M6_CP3_DEFN_P13_A5_Side_Anchor_Verification_20261210.md": "dd5e90125e6c72fd1fe189aef60ade61c5c0d70ddd6261c6ff02cf31ca12e576",
    "gates/Architecture_M6_CP3_CB296_TB255_A5_Side_Anchor_Verification_Exact_Manifest.md": "3e1c2495f9bad1f3d9c9d096c7c7a1586a681979b0c34da6a2f193fe39f3a5a3",
    "gates/Architecture_M6_CP3_CB296_TB255_A5_Side_Anchor_Verification_Slice_Case_Manifest.tsv": "ca965ed83123e5b28c6f279ef60751342d6e598c380d8dc85a6c38cc8c6f1771",
    "gates/Architecture_M6_CP3_CB295_TB254_A5_A4_Corner_Support_Binding_Slice_Case_Manifest.tsv": "bced8c0353610395489b767e12aab80e40f0810786c489bb78053f86959ef370",
    "Architecture_M6_CP3_CB296_P13_A5_Side_Anchor_Verification_Exact.diff": "699cc638f5b691918ee33b2017ca98f5f78911b656696cb007e611b9829b68e0",
    "gates/Architecture_M6_CP3_CB296_TB255_A5_Side_Anchor_Verification_Inherited_Log_Hashes.json": "287f4893cf1a3a990b3e7fbc5a52f96aa24a994fa617607ff890d30648f249d5"
}
PRE_IMAGES = {
    "include/directional/geometry/SurfaceCellTracing.h": "16992cc75b2182e8ff7e70d815bb75960d93ecfdb78f8deccfdc3dac9684048e",
    "src/geometry/SurfaceCellTracing.cpp": "98f76ca88877cdc697e3cd298738d74ed12bff74a1dfecfba1f8d4bbe0bda9ce",
    "src/pipeline/RemeshPipeline.cpp": "906d3035486b8ea2a4ca9ea3d2a4155795b5cd892ce49a32ac7a2e7719e58620",
    "tests/SurfaceCellsPhase10Tests.cpp": "36f4b86d14f66fc2b7aac944fc8f8ace8082996ef9ea9def296b791fc55254fe"
}
POST_BLOBS = {
    "include/directional/geometry/SurfaceCellTracing.h": "de45a98607e0386590e876ab694e5eda13bbd898",
    "src/geometry/SurfaceCellTracing.cpp": "8888b916f93e4c8c3809dda7891be7e4a491fac4",
    "src/pipeline/RemeshPipeline.cpp": "92338383c8f5da4128b370098f9804b21d700342",
    "tests/SurfaceCellsPhase10Tests.cpp": "be202566905605cda88d48e360c26fcdfee19275"
}
GITLINKS = {
    "external/eigen": "769c72fd8019e389810d1de1e7c243521a43b594",
    "external/googletest": "3940de91897160fea4815998e08d0fa3c2fb077e",
    "external/polyscope": "59da72df6517cab8379865899bdffdbc96171301"
}
APPENDED_TESTS = ('SurfaceCellChartSideRoutes.PeriodicChartPublishesCornerSourceBranches', 'SurfaceCellChartSideRoutes.PeriodicChartCornerBranchesRespectFaceGauge', 'SurfaceCellChartSideRoutes.PeriodicChartRejectsIncorrectCornerBranch')
APPENDED_ROWS = b'180\tGUARD\tperiodic-chart-corner-branch:surfacecellchartsideroutes.periodicchartpublishescornersourcebranches\tSurfaceCellChartSideRoutes.PeriodicChartPublishesCornerSourceBranches\tdirectional_surface_cell_producer_tests\tPASS\t-\n181\tGUARD\tperiodic-chart-corner-branch:surfacecellchartsideroutes.periodicchartcornerbranchesrespectfacegauge\tSurfaceCellChartSideRoutes.PeriodicChartCornerBranchesRespectFaceGauge\tdirectional_surface_cell_producer_tests\tPASS\t-\n182\tGUARD\tperiodic-chart-corner-branch:surfacecellchartsideroutes.periodicchartrejectsincorrectcornerbranch\tSurfaceCellChartSideRoutes.PeriodicChartRejectsIncorrectCornerBranch\tdirectional_surface_cell_producer_tests\tPASS\t-\n'
KNOWN_RED_ROWS = {"176", "177"}
ROW82_TEST = "RegionQuadMeshChainIsolationSheets.TorusMultiSheetRegionIsDeclinedBeforeAnySheetIsRead"
ROW82_RAW = "d3b6636b3fa4abae229e062bd3df6946266970df2ecf5eb35e7bfe57dea54a96"
ROW82_NORMALIZED = "bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5"
ROW82_RECEIPT = "ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable"

workspace = Path(os.environ["GITHUB_WORKSPACE"])
authority = workspace / ".agents/Directional"
temporary = Path(os.environ["RUNNER_TEMP"]) / TURN
output = Path(str(temporary) + "-result")
temporary.mkdir()
for directory in (output / "raw", output / "resources", output / "predictions", output / "baseline-red"):
    directory.mkdir(parents=True)

cases = []
ledger = []
predictions = {}
baseline_results = {}
immutable_roots = {}
immutable_files = {}
preflight_inventory = None
global_errors = []
boundary = {
    "turn": TURN, "artifact": PACKAGE["id"], "source": SOURCE,
    "prior_result_artifact": PRIOR["id"], "planned": 182,
    "attempted": 0, "executed": 0, "passed": 0, "normalized_equal": 0,
    "preflight": False, "postflight": False, "runtimeExecution": False,
    "compile": False, "configure": False, "relink": False,
    "repair": False, "benchmark": False, "discovery": False,
    "registration": False, "activation": False, "semanticPromotion": False,
    "scope": "frozen-focused-182-only", "full_gate_executed": False,
    "runtime_cutoff": None, "continue_after_runtime_failure": True,
}


def require(condition, message):
    if not condition:
        raise RuntimeError(message)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def file_digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def verify_hash(path, expected):
    require(file_digest(path) == expected, "SHA256 mismatch: " + str(path))


def file_record(path):
    require(not path.is_symlink() and path.is_file(), "not a regular file: " + str(path))
    status = path.stat()
    return {"sha256": file_digest(path), "mode": status.st_mode, "size": status.st_size}


def inventory(root):
    require(root.is_dir(), "missing inventory root: " + str(root))
    records = {}
    for path in sorted(root.rglob("*")):
        require(not path.is_symlink(), "symlink in immutable inventory: " + str(path))
        if path.is_file():
            records[path.relative_to(root).as_posix()] = file_record(path)
    return records


def snapshot():
    result = {"roots": {}, "files": {}, "errors": []}
    for label, root in immutable_roots.items():
        try:
            result["roots"][label] = inventory(root)
        except Exception as error:
            result["errors"].append(label + ": " + str(error))
    for label, path in immutable_files.items():
        try:
            result["files"][label] = file_record(path)
        except Exception as error:
            result["errors"].append(label + ": " + str(error))
    return result


def write_json(path, value):
    path.write_text(json.dumps(value, indent=2, sort_keys=True) + "\n")


def safe_checkpoint():
    try:
        write_json(output / "ledger.json", ledger)
        write_json(output / "execution-boundary.json", boundary)
    except Exception as error:
        message = "evidence-checkpoint: " + str(error)
        if message not in global_errors:
            global_errors.append(message)
        print(message, flush=True)


def legacy_normalized(data):
    data = data.replace(b"\r\n", b"\n")
    data = re.sub(
        rb"(?m)^(\[       OK \] [^\n]+) \([0-9]+ ms\)$", rb"\1 (ms)", data
    )
    return re.sub(
        rb"(?m)^(\[----------\] 1 test from [^\n]+|\[==========\] 1 test from 1 test suite ran\.) \([0-9]+ ms total\)$",
        rb"\1 (ms total)", data,
    )


def normalized(data):
    return re.sub(
        rb"(?m)^(\[  FAILED  \] [^\n]+) \([0-9]+ ms\)$", rb"\1 (ms)", legacy_normalized(data)
    )


def single_test(data, test, code):
    runs = re.findall(rb"(?m)^\[ RUN      \] ([^\r\n]+)", data)
    passed = re.findall(rb"(?m)^\[       OK \] ([^\r\n]+) \([0-9]+ ms\)\r?$", data)
    correct = runs == passed == [test.encode()]
    success = (
        code == 0 and correct and data.count(b"[  PASSED  ] 1 test.") == 1
        and b"[  SKIPPED ]" not in data and b"[  FAILED  ]" not in data
    )
    return success, runs


def manifest_entries(root):
    entries = {}
    for line in (root / "SHA256SUMS").read_text().splitlines():
        expected, name = line.split("  ", 1)
        path = PurePosixPath(name)
        require(re.fullmatch(r"[0-9a-f]{64}", expected), "invalid manifest hash")
        require(not path.is_absolute() and ".." not in path.parts, "unsafe manifest path")
        name = path.as_posix()
        require(name not in entries and name != "SHA256SUMS", "duplicate/self manifest entry")
        entries[name] = expected
    return entries


def fetch_artifact(specification, label):
    token = os.environ["GH_TOKEN"]
    require(token and "\n" not in token and "\r" not in token, "missing/invalid artifact credential")
    escaped = token.replace("\\", "\\\\").replace('"', '\\"')
    curl_config = ('header = "Authorization: Bearer ' + escaped + '"\n').encode()
    url = "https://api.github.com/repos/" + REPOSITORY + "/actions/artifacts/" + str(specification["id"])

    def curl(suffix, destination=None):
        command = ["curl", "--fail", "--silent", "--show-error", "--location", "--config", "-"]
        if destination is not None:
            command += ["--output", str(destination)]
        command.append(url + suffix)
        result = subprocess.run(command, input=curl_config, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        require(result.returncode == 0, "artifact download failed: " + label + " " + suffix)
        return result.stdout

    metadata = json.loads(curl(""))
    require(
        metadata["id"] == specification["id"]
        and metadata["digest"] == "sha256:" + specification["sha256"]
        and metadata["size_in_bytes"] == specification["size"]
        and metadata["workflow_run"]["id"] == specification["run"]
        and metadata["expired"] is False,
        "artifact metadata mismatch: " + label,
    )
    archive = temporary / (label + ".zip")
    curl("/zip", archive)
    require(archive.stat().st_size == specification["size"], "artifact size mismatch: " + label)
    verify_hash(archive, specification["sha256"])
    immutable_files[label + "-zip"] = archive
    with zipfile.ZipFile(archive) as package:
        names = package.namelist()
        require(len(names) == len(set(names)), "duplicate archive entry: " + label)
        for info in package.infolist():
            path = PurePosixPath(info.filename)
            require(not path.is_absolute() and ".." not in path.parts and "\\" not in info.filename,
                    "unsafe ZIP entry: " + label)
            require(not stat.S_ISLNK(info.external_attr >> 16), "ZIP symlink: " + label)
        if label == "package":
            for binary in BINARIES:
                require(package.getinfo("bin/" + binary).external_attr >> 16 == 0o100755,
                        "archived executable mode: " + binary)
    destination = temporary / label
    destination.mkdir()
    subprocess.run(["unzip", "-q", str(archive), "-d", str(destination)], check=True)
    immutable_roots[label] = destination
    verify_hash(destination / "SHA256SUMS", specification["manifest"])
    expected = manifest_entries(destination)
    actual = {name: record["sha256"] for name, record in inventory(destination).items()
              if name != "SHA256SUMS"}
    require(len(expected) == specification["entries"] and actual == expected,
            "artifact inventory mismatch: " + label)
    print("VERIFIED", label, specification["id"], len(expected), flush=True)
    return destination


def read_cases(path):
    with path.open(newline="") as stream:
        return list(csv.DictReader(stream, delimiter="\t"))


def preflight():
    require(re.fullmatch(r"[0-9a-f]{40}", SOURCE) is not None
            and all(type(PACKAGE[key]) is int and PACKAGE[key] > 0
                    for key in ("id", "run", "size"))
            and all(re.fullmatch(r"[0-9a-f]{64}", value) is not None
                    for value in (PACKAGE["sha256"], PACKAGE["manifest"], ARCHIVE_SHA256)),
            "unbound compile authority: replace only the seven frozen binding fields")
    require(os.environ["GITHUB_REPOSITORY"] == REPOSITORY and os.environ["TURN_ID"] == TURN,
            "repository/turn mismatch")
    require(os.access("/usr/bin/time", os.X_OK), "GNU time unavailable")
    for tool in ("curl", "unzip", "tar", "ldd", "nm"):
        require(shutil.which(tool) is not None, "missing host utility: " + tool)
    for relative, expected in FROZEN_FILES.items():
        path = authority / relative
        verify_hash(path, expected)
        immutable_files["executor-authority/" + relative] = path
    immutable_files["executor-harness"] = authority / "tools/periodic_chart_corner_branch_artifact_harness.sh"
    previous = authority / "turn-payloads/periodic-chart-side-branch/periodic_chart_side_branch_selector.tsv"
    prefix = previous.read_bytes()
    require(len(prefix) == 37528 and digest(prefix) == PRIOR_SELECTOR_SHA256,
            "TB263 179-row prefix mismatch")
    current = temporary / "periodic_chart_corner_branch_selector.tsv"
    current.write_bytes(prefix + APPENDED_ROWS)
    require(current.stat().st_size == 38206 and current.read_bytes().startswith(prefix),
            "TB263 179-row prefix mismatch")
    verify_hash(current, SELECTOR_SHA256)
    immutable_files["selector"] = current
    require(current.read_bytes() == (authority / PAYLOAD / "periodic_chart_corner_branch_selector.tsv").read_bytes(),
            "frozen selector bytes mismatch")
    selected = read_cases(current)
    require(len(selected) == 182 and [row["row"] for row in selected] == list(map(str, range(1, 183))),
            "exact 182-row selector required")
    require(len({row["identity"] for row in selected}) == len({row["test"] for row in selected}) == 182,
            "duplicate selector identity/test")
    require(all(row["kind"] == "GUARD" and row["expect"] == "PASS" and row["asserted_site"] == "-"
                and row["binary"] in BINARIES for row in selected), "selector contract mismatch")
    require(tuple(sum(row["binary"] == binary for row in selected) for binary in BINARIES) == (66, 10, 106),
            "selector binary distribution mismatch")
    require(tuple(row["test"] for row in selected[179:]) == APPENDED_TESTS
            and all(row["binary"] == BINARIES[2] for row in selected[179:])
            and selected[81]["test"] == ROW82_TEST, "appended/receipt row mismatch")
    cases.extend(selected)

    package = fetch_artifact(PACKAGE, "package")
    prior = fetch_artifact(PRIOR, "prior263")
    metadata = package / "metadata"
    require((metadata / "source-commit.txt").read_text().strip() == SOURCE, "compiled source mismatch")
    statuses = list(metadata.glob("source-status*.txt"))
    require(len(statuses) == 5 and all(path.stat().st_size == 0 for path in statuses), "unclean compiled source")
    require(all((metadata / name).read_text().strip() == "0"
                for name in ("build-exit-code.txt", "preflight-exit-code.txt")), "compile/preflight failed")
    require((metadata / "preflight-target.txt").read_text().strip() == BINARIES[0], "compile preflight target")
    require((metadata / "compiled-targets.txt").read_text().splitlines() == list(BINARIES), "compiled target set/order")
    require({"runtimeExecution=false", "exactArithmeticBackend=GMP", "semanticContracts=compiled-not-executed"}
            <= set((metadata / "command-boundary.txt").read_text().splitlines()), "compile boundary mismatch")
    require(all(value in (metadata / "gmp-evidence.txt").read_text()
                for value in ("libgmpxx.so", "libgmp.so")), "GMP/GMPXX link evidence missing")
    cache = (metadata / "CMakeCache.txt").read_text()
    require("DIRECTIONAL_ENABLE_GMP:BOOL=ON" in cache
            and "CMAKE_GTEST_DISCOVER_TESTS_DISCOVERY_MODE:UNINITIALIZED=PRE_TEST" in cache,
            "GMP/PRE_TEST configure evidence missing")
    dependencies = {}
    for line in (metadata / "dependency-revisions.txt").read_text().splitlines():
        match = re.fullmatch(r" ([0-9a-f]{40}) (\S+)(?: \(.*\))?", line)
        require(match is not None, "uninitialized/modified dependency receipt")
        require(match[2] not in dependencies, "duplicate dependency receipt")
        dependencies[match[2]] = match[1]
    require(len(dependencies) == 9 and all(dependencies.get(path) == sha for path, sha in GITLINKS.items()),
            "source gitlink/dependency mismatch")

    archive = package / "source" / ("source-" + SOURCE + ".tar.gz")
    verify_hash(archive, ARCHIVE_SHA256)
    with tarfile.open(archive) as source_archive:
        require(source_archive.pax_headers.get("comment") == SOURCE, "source archive commit mismatch")
        for member in source_archive.getmembers():
            path = PurePosixPath(member.name)
            require(not path.is_absolute() and ".." not in path.parts
                    and (member.isdir() or member.isfile()), "unsafe source archive member")
    source = temporary / "source"
    source.mkdir()
    subprocess.run(["tar", "-xzf", str(archive), "-C", str(source)], check=True)
    immutable_roots["source"] = source
    prior_inventory = json.loads((prior / "preflight-immutable-inventory.json").read_text())
    require(not prior_inventory["errors"] and prior_inventory ==
            json.loads((prior / "postflight-immutable-inventory.json").read_text()),
            "prior TB263 immutable source inventory mismatch")
    def semantic_inventory(records):
        return {name: record["sha256"] for name, record in records.items()
                if not name.startswith(".agents/") and name not in
                ("CHANGELOG.md", "STATUS", "TODO.md")}

    old_source = semantic_inventory(prior_inventory["roots"]["source"])
    new_source = semantic_inventory(inventory(source))
    require(set(old_source) == set(new_source) and
            {name for name in new_source if new_source[name] != old_source[name]} == set(POST_BLOBS),
            "CB304 to CB305 semantic source delta mismatch")
    require(all(old_source[path] == expected for path, expected in PRE_IMAGES.items()),
            "frozen prior source image mismatch")
    for directory in ("src", "include", "tests", "benchmarks", "cmake", ".github", "python", "tutorial", "benchmark-results"):
        archived = {name: record["sha256"] for name, record in inventory(source / directory).items()}
        executor = {name: record["sha256"] for name, record in inventory(workspace / directory).items()}
        require(archived == executor, "executor/product mismatch: " + directory)
        immutable_roots["executor/" + directory] = workspace / directory
    for relative in sorted(name for name in new_source if "/" not in name):
        require(file_digest(source / relative) == file_digest(workspace / relative),
                "executor root source mismatch: " + relative)
        immutable_files["executor/" + relative] = workspace / relative
    for relative, expected in POST_BLOBS.items():
        data = (source / relative).read_bytes()
        actual = hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest()
        require(actual == expected, "frozen postimage mismatch: " + relative)
    for relative, expected in FROZEN_FILES.items():
        verify_hash(source / ".agents/Directional" / relative, expected)

    template_path = source / ".agents/Directional/tools/periodic_chart_corner_branch_artifact_harness.sh"
    bound_template = template_path.read_text()
    substitutions = {
        "CB_SOURCE_SHA": SOURCE,
        "CB_PACKAGE_ARTIFACT_ID": PACKAGE["id"],
        "CB_COMPILE_RUN_ID": PACKAGE["run"],
        "CB_PACKAGE_ZIP_BYTES": PACKAGE["size"],
        "CB_PACKAGE_ZIP_SHA256": PACKAGE["sha256"],
        "CB_PACKAGE_MANIFEST_SHA256": PACKAGE["manifest"],
        "CB_SOURCE_ARCHIVE_SHA256": ARCHIVE_SHA256,
    }
    for name, value in substitutions.items():
        token = '"@' + name + '@"'
        require(bound_template.count(token) == 1, "compile binding token count: " + name)
        bound_template = bound_template.replace(token, json.dumps(value))
    require(bound_template.encode() == immutable_files["executor-harness"].read_bytes(),
            "bound harness differs from the seven-field template")

    view = temporary / "view"
    shutil.copytree(package / "bin", view / "bin")
    shutil.copytree(source / "benchmarks/fixtures", view / "test-data/benchmarks/fixtures")
    immutable_roots["execution-view"] = view
    for binary in BINARIES:
        original, staged = package / "bin" / binary, view / "bin" / binary
        require(file_digest(original) == file_digest(staged)
                and stat.S_IMODE(original.stat().st_mode) == stat.S_IMODE(staged.stat().st_mode) == 0o755,
                "extracted/staged executable mismatch: " + binary)
        linked = subprocess.check_output(["ldd", str(staged)], text=True)
        require("not found" not in linked and "libgmp.so" in linked
                and (binary == BINARIES[1] or "libgmpxx.so" in linked), "unavailable GMP runtime: " + binary)
        (output / ("dependencies-" + binary + ".txt")).write_text(linked)
        symbols = subprocess.check_output(["nm", "-C", "--defined-only", str(staged)], text=True)
        symbol_names = [line.split(maxsplit=2)[-1] for line in symbols.splitlines() if line.strip()]
        for case in cases:
            if case["binary"] == binary:
                suite, name = case["test"].split(".", 1)
                test_body = suite + "_" + name + "_Test::TestBody()"
                require(sum(symbol == test_body or symbol.endswith("::" + test_body)
                            for symbol in symbol_names) == 1,
                        "missing or duplicate compiled test body: " + case["test"])

    prior_boundary = json.loads((prior / "execution-boundary.json").read_text())
    require(prior_boundary["artifact"] == 16805025921 and prior_boundary["source"] == PRIOR_SOURCE
            and prior_boundary["planned"] == prior_boundary["attempted"] == prior_boundary["executed"] == 179
            and prior_boundary["passed"] == prior_boundary["normalized_equal"] == 177
            and prior_boundary["preflight"] is True and prior_boundary["postflight"] is True
            and prior_boundary["unexecuted"] == [] and prior_boundary["errors"] == []
            and prior_boundary["complete_slice"] is True and prior_boundary["row_failure_count"] == 2
            and prior_boundary["scope_expectations_met"] is True and prior_boundary["known_red_count"] == 2
            and prior_boundary["all_selected_tests_passed"] is False
            and prior_boundary["turn"] == "M6-CP3-TB-EXEC-263"
            and prior_boundary["valid_execution"] is True and prior_boundary["outcome"] == "REVIEW_REQUIRED"
            and all(prior_boundary[key] is False for key in ("compile", "configure", "relink", "repair", "benchmark",
                                                            "discovery", "registration", "activation", "semanticPromotion", "full_gate_executed")),
            "prior TB263 boundary mismatch")
    old_ledger = json.loads((prior / "ledger.json").read_text())
    old = {str(row["row"]): row for row in old_ledger}
    require(len(old_ledger) == 179 and set(old) == set(map(str, range(1, 180))), "prior TB263 row coverage")
    inheritance_cases = []
    ordered_inheritance = []
    for case in cases[:179]:
        key = case["row"]
        row = old[key]
        require(all(row[field] == case[field] for field in ("row", "identity", "test", "binary")),
                "prior row identity mismatch: " + key)
        raw = prior / "raw" / (key + ".log")
        verify_hash(raw, row["log_sha256"])
        data = raw.read_bytes()
        require(digest(normalized(data)) == row["normalized_sha256"],
                "prior normalized hash mismatch: " + key)
        resources = parse_resources(prior / "resources" / (key + ".time.txt"))
        validate_resource_exit(resources, row["exit"])
        require(all(row[field] == resources[field] for field in resources),
                "prior resource record mismatch: " + key)
        require(row["termination_signal"] is None and row["errors"] == [], "prior abnormal result: " + key)
        classified = classify_test_result(data, case["test"], row["exit"])
        require(classified["selected_tests"] == row["selected_tests"] == [case["test"]]
                and classified["verdict"] == row["verdict"]
                and classified["classifications"] == row["classifications"],
                "prior raw outcome mismatch: " + key)
        prior_red = key in KNOWN_RED_ROWS
        expected_verdict, expected_exit = ("RED", 1) if prior_red else ("PASS", 0)
        require(row["verdict"] == expected_verdict
                and row["exit"] == row["resource_exit"] == expected_exit
                and row["test_passed"] is (not prior_red) and row["launched"] is True
                and row["classifications"] == (["semantic-red-needs-review"] if prior_red else []),
                "prior baseline outcome changed: " + key)
        if int(key) <= 177:
            require(row["predicted_log_equal"] is True and row["prediction"] == "TB262-raw-log"
                    and row["baseline_result_equal"] is True
                    and row["baseline_verdict"] == expected_verdict and row["baseline_exit"] == expected_exit
                    and row["known_red_match"] is prior_red
                    and (prior / "predictions" / (key + ".log")).read_bytes() == normalized(data),
                    "prior inherited prediction mismatch: " + key)
        else:
            require(row["predicted_log_equal"] is None and row["prediction"] == "none"
                    and row["baseline_result_equal"] is None
                    and row["baseline_verdict"] is None and row["baseline_exit"] is None,
                    "prior appended prediction mismatch: " + key)
        if prior_red:
            (output / "baseline-red" / (key + ".log")).write_bytes(data)
        baseline = normalized(data)
        if key == "82":
            receipt = re.findall(rb"(?m)^ISOLATION_SHEET_CHAIN_RECEIPT [^\r\n]+", data)
            require(row["log_sha256"] == ROW82_RAW and row["normalized_sha256"] == ROW82_NORMALIZED
                    and receipt == [ROW82_RECEIPT.encode()] and row["observed_receipt"] == [ROW82_RECEIPT],
                    "prior observed row82 receipt mismatch")
        record = {field: case[field] for field in ("row", "identity", "test", "binary")}
        record.update(raw_sha256=digest(data), legacy_normalized_sha256=digest(legacy_normalized(data)),
                      normalized_sha256=digest(baseline), baseline_verdict=row["verdict"], baseline_exit=row["exit"])
        inheritance_cases.append(record)
        ordered_inheritance.append(key + "\t" + digest(baseline) + "\n")
        baseline_results[key] = (row["verdict"], row["exit"])
        predictions[key] = baseline
        (output / "predictions" / (key + ".log")).write_bytes(baseline)
    require(len(baseline_results) == len(predictions) == 179, "missing baseline or expected outputs")
    require(digest("".join(ordered_inheritance).encode()) == ORDERED_INHERITANCE_SHA256,
            "frozen TB263 ordered inheritance digest mismatch")
    inheritance = {
        "source": PRIOR_SOURCE, "result_artifact": PRIOR["id"], "run": PRIOR["run"],
        "result_zip_sha256": PRIOR["sha256"], "selector_bytes": len(prefix),
        "selector_sha256": digest(prefix), "rows": len(inheritance_cases),
        "ordered_digest_format": "row<TAB>normalized_sha256<LF>",
        "ordered_normalized_sha256": ORDERED_INHERITANCE_SHA256,
        "normalization": "TB263 timing rules only; assertion text, source locations, order and counts remain exact",
        "repair_rows": [], "unchanged_rows": 179, "known_red_rows": ["176", "177"],
        "repair_expected_normalized_sha256": {}, "cases": inheritance_cases,
    }
    inheritance_bytes = (json.dumps(inheritance, indent=2) + "\n").encode()
    require(len(inheritance_bytes) == 112879 and digest(inheritance_bytes) == INHERITANCE_SHA256,
            "frozen TB263 inheritance mismatch")
    require(inheritance_bytes == (authority / PAYLOAD / "periodic_chart_corner_branch_inherited_results.json").read_bytes(),
            "frozen inherited result bytes mismatch")
    return view


def classify_test_result(data, test, code):
    passed, runs = single_test(data, test, code)
    result = {
        "test_passed": passed, "verdict": "ABNORMAL", "classifications": [],
        "selected_tests": [name.decode("utf-8", errors="replace") for name in runs],
    }
    failures = result["classifications"]
    if not runs:
        failures.append("orchestration-zero-selection")
    elif runs != [test.encode()]:
        failures.append("orchestration-wrong-selection")
    if b"[  SKIPPED ]" in data:
        failures.append("orchestration-skipped-test")
    if passed:
        result["verdict"] = "PASS"
    elif runs == [test.encode()] and code == 1 and b"[  FAILED  ]" in data:
        result["verdict"] = "RED"
        failures.append("semantic-red-needs-review")
    elif runs == [test.encode()] and code is not None and code != 0:
        failures.append("reached-test-abnormal-needs-review")
    else:
        failures.append("orchestration-abnormal-test-result")
    return result


def parse_resources(path):
    result = {"termination_signal": None}
    for line in path.read_text().splitlines():
        signal_match = re.fullmatch(r"Command terminated by signal ([0-9]+)", line.strip())
        if signal_match:
            require(result["termination_signal"] is None, "duplicate termination signal")
            result["termination_signal"] = int(signal_match[1])
            require(1 <= result["termination_signal"] <= 64, "invalid termination signal")
        elif "Elapsed (wall clock) time" in line:
            seconds = 0.0
            for part in line.rsplit(": ", 1)[1].split(":"):
                seconds = seconds * 60 + float(part)
            result["wall_seconds"] = seconds
        elif "Maximum resident set size" in line:
            result["peak_rss_kib"] = int(line.rsplit(": ", 1)[1])
        elif line.strip().startswith("Exit status:"):
            result["resource_exit"] = int(line.rsplit(": ", 1)[1])
    require(set(result) == {"wall_seconds", "peak_rss_kib", "resource_exit", "termination_signal"},
            "incomplete resource record")
    require(math.isfinite(result["wall_seconds"]) and result["wall_seconds"] >= 0
            and result["peak_rss_kib"] >= 0, "invalid resource values")
    return result


def validate_resource_exit(resources, process_exit):
    termination_signal = resources["termination_signal"]
    if termination_signal is None:
        require(resources["resource_exit"] == process_exit, "resource/process exit mismatch")
    else:
        require(process_exit in (-termination_signal, 128 + termination_signal),
                "termination signal/process exit mismatch")
        require(resources["resource_exit"] in (0, 128 + termination_signal),
                "termination signal/resource exit mismatch")


def execute_case(case, view):
    key, test = case["row"], case["test"]
    raw = output / "raw" / (key + ".log")
    resource = output / "resources" / (key + ".time.txt")
    work = temporary / "run" / key
    row = {field: case[field] for field in ("row", "identity", "test", "binary")}
    row.update(exit=None, verdict="ABNORMAL", launched=False, predicted_log_equal=None,
               normalized_sha256=None, log_sha256=None, wall_seconds=None, peak_rss_kib=None,
               resource_exit=None, termination_signal=None, classifications=[], errors=[], test_passed=False,
               prediction="TB263-raw-log" if key in predictions else "none",
               required_verdict="PASS", baseline_verdict=baseline_results[key][0] if key in baseline_results else None,
               baseline_exit=baseline_results[key][1] if key in baseline_results else None,
               baseline_result_equal=None)
    try:
        work.mkdir(parents=True)
        command = ["/usr/bin/time", "-v", "-o", str(resource), "env",
                   "GTEST_FAIL_IF_NO_TEST_SELECTED=1", "GTEST_COLOR=no",
                   str(view / "bin" / case["binary"]), "--gtest_filter=" + test]
        environment = os.environ.copy()
        environment.pop("GH_TOKEN", None)
        environment["LC_ALL"] = "C"
        with raw.open("wb") as stream:
            process = subprocess.Popen(command, cwd=work, env=environment, stdout=stream, stderr=subprocess.STDOUT)
            row["launched"] = True
            row["exit"] = process.wait()
    except Exception as error:
        row["classifications"].append("orchestration-launch-error")
        row["errors"].append(str(error))

    try:
        data = raw.read_bytes()
        row["log_sha256"] = digest(data)
        row["normalized_sha256"] = digest(normalized(data))
        classified = classify_test_result(data, test, row["exit"])
        row["classifications"].extend(classified.pop("classifications"))
        row.update(classified)
        if key in predictions:
            row["predicted_log_equal"] = normalized(data) == predictions[key]
            if not row["predicted_log_equal"]:
                row["classifications"].append("inherited-log-mismatch")
        if key == "82":
            receipts = re.findall(rb"(?m)^ISOLATION_SHEET_CHAIN_RECEIPT [^\r\n]+", data)
            row["observed_receipt"] = [value.decode("utf-8", errors="replace") for value in receipts]
            if receipts != [ROW82_RECEIPT.encode()]:
                row["classifications"].append("refusal-receipt-mismatch")
    except Exception as error:
        row["classifications"].append("orchestration-raw-log-error")
        row["errors"].append(str(error))

    try:
        row.update(parse_resources(resource))
        validate_resource_exit(row, row["exit"])
    except Exception as error:
        row["classifications"].append("orchestration-resource-error")
        row["errors"].append(str(error))
    if any(value.startswith("orchestration-") for value in row["classifications"]):
        row["verdict"] = "ABNORMAL"
    if key in predictions:
        prior_red = key in KNOWN_RED_ROWS
        row["baseline_result_equal"] = (
            row["predicted_log_equal"] is True and row["errors"] == []
            and row["verdict"] == baseline_results[key][0]
            and row["exit"] == row["resource_exit"] == baseline_results[key][1]
            and row["termination_signal"] is None
            and row["classifications"] == (["semantic-red-needs-review"] if prior_red else [])
        )
        row["known_red_match"] = prior_red and row["baseline_result_equal"]
        if not row["baseline_result_equal"]:
            row["classifications"].append("inherited-result-mismatch")
    row["classification"] = ",".join(row["classifications"]) if row["classifications"] else "pass"
    return row


try:
    execution_view = preflight()
    preflight_inventory = snapshot()
    require(not preflight_inventory["errors"], "preflight inventory capture failed")
    write_json(output / "preflight-immutable-inventory.json", preflight_inventory)
    boundary["preflight"] = True
    print("PREFLIGHT 182 rows; 179 authenticated baseline results; 177 PASS and two RED retained; all requirements remain PASS; rows180-182 have no observed output prediction", flush=True)
except Exception as error:
    global_errors.append("preflight: " + str(error))
    print("PREFLIGHT FAILED", error, flush=True)

if boundary["preflight"]:
    for case in cases:
        try:
            row = execute_case(case, execution_view)
        except Exception as error:
            row = {field: case[field] for field in ("row", "identity", "test", "binary")}
            row.update(exit=None, verdict="ABNORMAL", launched=False, predicted_log_equal=None,
                       test_passed=False, classification="orchestration-unexpected-row-error",
                       classifications=["orchestration-unexpected-row-error"], errors=[str(error)])
        ledger.append(row)
        boundary["attempted"] += 1
        boundary["executed"] += int(row["launched"])
        boundary["passed"] += int(row["verdict"] == "PASS")
        boundary["normalized_equal"] += int(row["predicted_log_equal"] is True)
        boundary["runtimeExecution"] = boundary["executed"] > 0
        print(json.dumps(row, sort_keys=True), flush=True)
        safe_checkpoint()

postflight_inventory = snapshot()
if preflight_inventory is None:
    preflight_inventory = postflight_inventory
write_json(output / "preflight-immutable-inventory.json", preflight_inventory)
write_json(output / "postflight-immutable-inventory.json", postflight_inventory)
boundary["postflight"] = (boundary["preflight"] and not postflight_inventory["errors"]
                          and postflight_inventory == preflight_inventory)
if boundary["preflight"] and not boundary["postflight"]:
    global_errors.append("postflight-immutable-inventory-mismatch")
boundary["unexecuted"] = [str(index) for index in range(1, 183)
                          if not any(row["row"] == str(index) and row["launched"] for row in ledger)]
boundary["complete_slice"] = boundary["attempted"] == boundary["executed"] == 182
boundary["valid_execution"] = (
    boundary["preflight"] and boundary["postflight"] and boundary["complete_slice"]
    and not global_errors
    and not any(any(value.startswith("orchestration-") for value in row["classifications"]) for row in ledger)
)
boundary["known_red_count"] = sum(row.get("known_red_match") is True for row in ledger)
boundary["scope_expectations_met"] = (
    boundary["valid_execution"] and boundary["passed"] == 180
    and boundary["normalized_equal"] == 179 and boundary["known_red_count"] == 2
    and all(row.get("baseline_result_equal") is True for row in ledger if row["row"] in predictions)
    and all(row["verdict"] == "PASS" and row["errors"] == [] and row["classifications"] == []
            for row in ledger if row["row"] not in predictions)
)
boundary["all_selected_tests_passed"] = boundary["valid_execution"] and boundary["passed"] == 182
boundary["outcome"] = "REVIEW_REQUIRED" if boundary["valid_execution"] else "INVALID_EXECUTION"
boundary["errors"] = global_errors
boundary["row_failure_count"] = sum(bool(row["classifications"]) for row in ledger)
write_json(output / "ledger.json", ledger)
write_json(output / "execution-boundary.json", boundary)
write_json(output / "failure-classification.json", {
    "outcome": boundary["outcome"], "global_errors": global_errors,
    "rows": [{key: row[key] for key in ("row", "identity", "verdict", "classifications", "errors")}
             for row in ledger if row["classifications"]],
    "semantic_promotion": False,
    "next_action": "independent Review; no package repair or acceptance advancement",
})
result_files = inventory(output)
result_manifest = {name: record["sha256"] for name, record in result_files.items() if name != "SHA256SUMS"}
(output / "SHA256SUMS").write_text("".join(value + "  " + name + "\n"
                                          for name, value in sorted(result_manifest.items())))
require(not boundary["valid_execution"] or (len(result_manifest) == 553 and set(result_manifest) == (
    {"raw/" + str(index) + ".log" for index in range(1, 183)}
    | {"resources/" + str(index) + ".time.txt" for index in range(1, 183)}
    | {"predictions/" + str(index) + ".log" for index in range(1, 180)}
    | {"baseline-red/" + key + ".log" for key in KNOWN_RED_ROWS}
    | {"dependencies-" + binary + ".txt" for binary in BINARIES}
    | {"execution-boundary.json", "failure-classification.json", "ledger.json",
       "preflight-immutable-inventory.json", "postflight-immutable-inventory.json"}
)), "complete result coverage mismatch")
require(manifest_entries(output) == result_manifest, "result manifest self/coverage mismatch")
require({name: record["sha256"] for name, record in inventory(output).items() if name != "SHA256SUMS"}
        == result_manifest, "result manifest final hash mismatch")
print("FINAL", json.dumps(boundary, sort_keys=True), flush=True)
raise SystemExit(1)
PY
