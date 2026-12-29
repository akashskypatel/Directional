#!/usr/bin/env python3
# CLAUDE_field_summary.py (scratch, round 19). Reads field_sweep/SHAPE.tsv for every shape and prints the compact summary used
# in the ledger and the hand-back: default row, rows whose interior count or rim share differ from the default, smooth rows.
import csv
import sys
BASE = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region/field_sweep/"
SHAPES = ["vase", "plane", "cylinder", "close_sheets", "multi_face_seam", "thin_bent_tube", "sphere_prescribed"]
def load(s):
    return list(csv.DictReader(open(BASE + s + ".tsv"), delimiter="\t"))
for s in SHAPES:
    rows = load(s)
    d = next(r for r in rows if r["name"] == "reg_default")
    print("%s: chi=%s boundary_edges=%s | default: n_int=%s n_bnd=%s min_share=%s mean_share=%s align=%s/%s/%s Es=%s sum_int/4=%s" % (
        s, d["chi"], d["boundary_edges"], d["n_int"], d["n_bnd_sing"], d["share_min"], d["share_mean"],
        d["align_mean_deg"], d["align_p90_deg"], d["align_max_deg"], d["Es"], d["sum_int_over4"]))
    for r in rows:
        if r["name"] == "reg_default":
            continue
        changed = (r["n_int"] != d["n_int"]) or (r["n_bnd_sing"] != d["n_bnd_sing"])
        if changed or r["method"] == "smooth":
            print("    %-28s n_int=%-3s n_bnd=%-4s min_share=%-6s mean_share=%-6s align=%s/%s/%s Es=%s sum_int/4=%s" % (
                r["name"], r["n_int"], r["n_bnd_sing"], r["share_min"], r["share_mean"], r["align_mean_deg"],
                r["align_p90_deg"], r["align_max_deg"], r["Es"], r["sum_int_over4"]))
