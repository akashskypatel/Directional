# CLAUDE_solver_summary.py (scratch only, round 17 task 1): one row per run under runs/solver, byte-identity comparisons.
# Usage: python3 -I CLAUDE_solver_summary.py > runs/solver/summary.tsv (table to stdout, comparisons after a blank line)
import hashlib, os, re, subprocess, sys
ROOT = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region"
RUNS = os.path.join(ROOT, "runs", "solver")
MESH_CHECK = os.path.join(ROOT, "tools", "CLAUDE_mesh_check.py")
T_REL = 2.0 ** -38  # DESIGN coincidence bound, relative part (t_f = min(2^-38 L_f, 2^-20 h_f))

def sha(path):
    if not os.path.exists(path):
        return ""
    with open(path, "rb") as f:
        return hashlib.sha256(f.read()).hexdigest()

def kv(line):
    return dict(p.split("=", 1) for p in line.split() if "=" in p)

def mesh_check(path):
    if not os.path.exists(path):
        return {}
    out = subprocess.run([sys.executable, "-I", MESH_CHECK, path], capture_output=True, text=True, timeout=600).stdout
    line = next((l for l in out.splitlines() if l.startswith("CLAUDE_MESH")), "")
    return kv(line)

def parse_dir(d):
    row = {}
    res = ""
    stdout = os.path.join(d, "stdout.txt")
    if os.path.exists(stdout):
        res = next((l for l in open(stdout, errors="replace") if l.startswith("RESULT")), "")
    row.update(kv(res))
    rc = open(os.path.join(d, "rc.txt")).read().strip() if os.path.exists(os.path.join(d, "rc.txt")) else "rc=missing"
    row["rc"] = rc.replace("rc=", "")
    times, refused, snaps, exact = [], [], [], []
    err = os.path.join(d, "stderr.txt")
    if os.path.exists(err):
        for line in open(err, errors="replace"):
            if line.startswith("CLAUDE_SQMAP_TIME"):
                m = re.search(r"seconds=([0-9.eE+-]+)", line)
                if m: times.append(float(m.group(1)))
            elif line.startswith("CLAUDE_SQMAP_REFUSED"):
                m = re.search(r"reason=(\S+)", line)
                refused.append(m.group(1) if m else "?")
            elif line.startswith("CLAUDE_SQMAP_SNAP_EXACT"):
                m = re.search(r"error=([0-9.eE+-]+),([0-9.eE+-]+)", line)
                exact.append(max(float(m.group(1)), float(m.group(2))) if m else -1.0)
            elif line.startswith("CLAUDE_SQMAP_SNAP "):
                vals = dict(re.findall(r"(\w+)=([^ ]+)", line))
                def pair(name):
                    a, b = vals[name].split(",")
                    return float(a), float(b)
                r0 = pair("residual0"); corr = pair("correction"); r1 = pair("residual1")
                B = float(vals["boundary_length"]); L = float(vals["shortest_edge"])
                snap_src = max(corr) * B / 4.0
                ratio = snap_src / (T_REL * L) if L > 0 else float("inf")
                snaps.append({"region": vals["region"], "free": int(vals["free"]), "r0": max(r0), "corr": max(corr),
                              "r1": max(r1), "snap_src": snap_src, "t_rel": T_REL * L, "ratio": ratio})
    row["sq_n"] = len(times)
    row["sq_sum_s"] = f"{sum(times):.4f}" if times else ""
    row["sq_max_s"] = f"{max(times):.4f}" if times else ""
    row["refused"] = ";".join(sorted(set(refused))) + (f"x{len(refused)}" if refused else "")
    if snaps:
        worst = max(snaps, key=lambda s: s["ratio"])
        row["snap_n"] = len(snaps)
        row["snap_res0_max"] = f"{max(s['r0'] for s in snaps):.3e}"
        row["snap_corr_max"] = f"{max(s['corr'] for s in snaps):.3e}"
        row["snap_res1_max"] = f"{max(s['r1'] for s in snaps):.3e}"
        row["snap_src_max"] = f"{max(s['snap_src'] for s in snaps):.3e}"
        row["snap_ratio_max"] = f"{worst['ratio']:.3e}"
        row["snap_ratio_region"] = f"r{worst['region']}(free {worst['free']})"
        row["snap_ratio_over1"] = str(sum(1 for s in snaps if s["ratio"] > 1.0))
    if exact:
        row["exact_err_max"] = f"{max(exact):.3e}"
        row["exact_regions"] = str(len(exact))
    row["quad_sha"] = sha(os.path.join(d, "out.quad.obj"))
    # refusal reason as printed by the driver (empty when produced)
    reasons = [l for l in read_lines(os.path.join(d, "stdout.txt")) if l.startswith("COMPLETION_FAILURE")]
    row["reason"] = reasons[0].split(" ", 1)[1] if reasons else ""
    row["field_sha"] = sha(os.path.join(d, "out.field.rawfield"))
    mc = mesh_check(os.path.join(d, "out.quad.obj"))
    for k in ("valid", "folded", "collapsed", "closed", "chi", "components", "angle_min", "angle_max", "min_adj_cos"):
        if k in mc: row["m_" + k] = mc[k]
    return row

def walk():
    rows = {}
    for group in sorted(os.listdir(RUNS)):
        gdir = os.path.join(RUNS, group)
        if not os.path.isdir(gdir): continue
        for name in sorted(os.listdir(gdir)):
            d = os.path.join(gdir, name)
            if not os.path.isdir(d): continue
            arm, _, key = name.partition("_")
            rows[(group, key, arm)] = parse_dir(d)
    return rows

def read_lines(path):
    try:
        with open(path) as fh:
            return fh.read().splitlines()
    except OSError:
        return []

def compare(rows):
    pairs = [("ref", "ex32", "self-check: exact 32 bits vs unmodified build"),
             ("ex48", "bn48", "solver effect at 48 bits (exact vs binary64)"),
             ("ex32", "bn32", "solver effect at 32 bits (exact vs binary64)"),
             ("bn48", "bn48s", "probe inertness (bn48 vs bn48 with snap probe)"),
             ("bn32", "bn32s", "probe inertness (bn32 vs bn32 with snap probe)"),
             ("bn48", "bn48-rep", "repeatability (bn48 twice)"),
             ("bn48", "bn32", "weight bits under binary64 (48 vs 32)"),
             ("ex48", "ex32", "weight bits under exact (48 vs 32)")]
    out = []
    keys = sorted({(g, k) for (g, k, a) in rows})
    for g, k in keys:
        for a, b, label in pairs:
            ra = rows.get((g, k, a))
            # a repeat run is stored under key + "-rep" with the same arm name
            rb = rows.get((g, k + "-rep", b[:-4])) if b.endswith("-rep") else rows.get((g, k, b))
            if not ra or not rb: continue
            same_f = ra["field_sha"] == rb["field_sha"] and ra["field_sha"] != ""
            if not ra["quad_sha"] and not rb["quad_sha"]:
                verdict = "BOTH-REFUSED"
            elif not ra["quad_sha"] or not rb["quad_sha"]:
                verdict = "ONE-REFUSED"
            else:
                verdict = "IDENTICAL" if ra["quad_sha"] == rb["quad_sha"] else "DIFFERENT"
            reason = "" if verdict == "IDENTICAL" else f"\treason {ra.get('reason', '')!r} vs {rb.get('reason', '')!r}"
            out.append(f"{g}\t{k}\t{a} vs {b}\t{verdict}\tfield={'same' if same_f else 'diff'}\tquads {ra.get('quads', ra.get('status'))} vs {rb.get('quads', rb.get('status'))}\t{label}{reason}")
    return out

if __name__ == "__main__":
    rows = walk()
    cols = ["status", "quads", "remesh_seconds", "rc", "sq_n", "sq_sum_s", "sq_max_s", "refused", "snap_n", "snap_res0_max",
            "snap_corr_max", "snap_res1_max", "snap_src_max", "snap_ratio_max", "snap_ratio_region", "snap_ratio_over1",
            "exact_err_max", "exact_regions", "m_valid", "m_folded", "m_collapsed", "m_closed", "m_chi", "m_components",
            "m_angle_min", "m_angle_max", "quad_sha", "field_sha"]
    print("group\tkey\tarm\t" + "\t".join(cols))
    for (g, k, a), r in sorted(rows.items()):
        vals = []
        for c in cols:
            v = r.get(c, "")
            if c in ("quad_sha", "field_sha") and v: v = v[:12]
            vals.append(str(v))
        print(f"{g}\t{k}\t{a}\t" + "\t".join(vals))
    print()
    for line in compare(rows):
        print(line)
