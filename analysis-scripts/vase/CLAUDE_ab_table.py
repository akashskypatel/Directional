#!/usr/bin/env python3
# CLAUDE_ab_table.py [RUNS_DIR] (scratch, round 17). One row per runs/ab/TAG: status and reason from stdout, check.json
# measures, run time, and the byte comparison with TAG_rep when a repeat exists. Prints a tab-separated table.
import filecmp
import json
import os
import re
import sys

base = sys.argv[1] if len(sys.argv) > 1 else "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region/runs/ab"
cols = ["tag", "status", "reason", "quads", "out_loops", "src_loops", "irregular", "ang_min", "ang_p5", "ang_max", "ang_p95",
        "lw_max", "lw_med", "lw_p95", "rim_o2s_max", "rim_s2o_max", "rim_o2s_share_w", "rim_s2o_share_w",
        "field_mean", "field_p95", "mesh", "sec", "repeat"]
print("\t".join(cols))
for tag in sorted(os.listdir(base)):
    d = os.path.join(base, tag)
    if not os.path.isdir(d) or tag.endswith("_rep"):
        continue
    stdout = open(os.path.join(d, "stdout.txt")).read() if os.path.exists(os.path.join(d, "stdout.txt")) else ""
    result = re.findall(r"^RESULT (.*)$", stdout, re.M)
    failure = re.findall(r"^COMPLETION_FAILURE (.*)$", stdout, re.M)
    chk = json.load(open(os.path.join(d, "check.json"))) if os.path.exists(os.path.join(d, "check.json")) else {}
    produced = chk.get("produced", False)
    status = "produced" if produced else "refused"
    reason = failure[0] if failure else (result[0][:90] if result else "no RESULT")
    sec = open(os.path.join(d, "time.txt")).read().strip().split("=")[-1] if os.path.exists(os.path.join(d, "time.txt")) else ""
    rep_dir = os.path.join(base, tag + "_rep")
    rep_out = os.path.join(rep_dir, "out.quad.obj")
    if os.path.isdir(rep_dir):
        rep_stdout = open(os.path.join(rep_dir, "stdout.txt")).read() if os.path.exists(os.path.join(rep_dir, "stdout.txt")) else ""
        same_result = re.findall(r"^(RESULT|COMPLETION_FAILURE) .*$", stdout, re.M) == re.findall(r"^(RESULT|COMPLETION_FAILURE) .*$", rep_stdout, re.M)
        if produced and os.path.exists(rep_out):
            repeat = "bytes same" if filecmp.cmp(rep_out, os.path.join(d, "out.quad.obj"), shallow=False) else "bytes differ"
        elif not produced and not os.path.exists(rep_out):
            repeat = "refusal same" if same_result else "refusal differs"
        else:
            repeat = "one produced, one refused"
    else:
        repeat = "n/a"
    mesh = ""
    line = chk.get("mesh_check", "")
    if line:
        mesh = line.replace("CLAUDE_MESH ", "")[:120]
    def g(key, fmt="%.3g"):
        v = chk.get(key)
        return "" if v is None else (fmt % v)
    row = [tag, status, reason, g("quads", "%d"), g("out_loops", "%d"), g("source_loops", "%d"), g("irregular_interior", "%d"),
           g("angle_min", "%.1f"), g("angle_p5", "%.1f"), g("angle_max", "%.1f"), g("angle_p95", "%.1f"),
           g("lw_max", "%.2f"), g("lw_median", "%.2f"), g("lw_p95", "%.2f"),
           g("rim_out_to_src_max"), g("rim_src_to_out_max"), g("rim_out_to_src_max_share_wanted", "%.3f"),
           g("rim_src_to_out_max_share_wanted", "%.3f"), g("field_angle_mean", "%.2f"), g("field_angle_p95", "%.2f"),
           mesh, sec, repeat]
    print("\t".join(str(x) for x in row))
