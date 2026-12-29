#!/usr/bin/env python3
# CLAUDE_fold_report.py RUNDIR SOURCE_OFF [PNG] (scratch, round 17). Reads the print-only diagnostic of one run
# (RUNDIR/stdout.txt, RUNDIR/stderr.txt from CLAUDE_TRIAL_QUAD_ALL=1 and CLAUDE_TRIAL_SPAN_DUMP=1) and prints every
# failing quad: region, quad, signs, the corners with class, turn angle, offset over the short edge, edge lengths,
# length, width, aspect, and the bend under the quad. Writes PNG with each failing quad drawn to scale in its own plane
# (source faces under it in grey, the reference normal as the view axis, scale bar = wanted edge when given).
import math
import os
import re
import sys
import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import importlib.util  # noqa: E402
_spec = importlib.util.spec_from_file_location("chk", os.path.join(os.path.dirname(os.path.abspath(__file__)), "CLAUDE_ab_check.py"))
chk = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(chk)

rundir, source = sys.argv[1], sys.argv[2]
png = sys.argv[3] if len(sys.argv) > 3 else os.path.join(rundir, "fold_quads.png")
stdout = open(os.path.join(rundir, "stdout.txt")).read()
stderr = open(os.path.join(rundir, "stderr.txt")).read() if os.path.exists(os.path.join(rundir, "stderr.txt")) else ""
S, SF = chk.read_mesh(source)
diag = float(np.linalg.norm(S.max(axis=0) - S.min(axis=0)))
ratio = float(re.search(r"r([0-9.]+)_", os.path.basename(rundir)).group(1)) if re.search(r"r([0-9.]+)_", os.path.basename(rundir)) else None
wanted = ratio * diag if ratio else None

fails = re.findall(r"^CLAUDE_QUAD_FAIL region=(\d+) quad=(\d+) reason=(\S+)", stdout, re.M)
region_fails = re.findall(r"^CLAUDE_REGION_FAIL region=(\d+) reason=(\S+)", stdout, re.M)
details = []
lines = stdout.splitlines()
for i, line in enumerate(lines):
    m = re.match(r"^CLAUDE_QUAD_DETAIL region=(\d+) quad=(\d+) signs=(-?\d),(-?\d),(-?\d),(-?\d) crossing=(\d) normal=(\S+),(\S+),(\S+) normalNorm=(\S+) shortEdge=(\S+) length=(\S+) width=(\S+) edges=(\S+),(\S+),(\S+),(\S+)", line)
    if not m:
        continue
    g = m.groups()
    d = dict(region=int(g[0]), quad=int(g[1]), signs=[int(x) for x in g[2:6]], crossing=int(g[6]),
             normal=[float(x) for x in g[7:10]], normalNorm=float(g[10]), shortEdge=float(g[11]), length=float(g[12]),
             width=float(g[13]), edges=[float(x) for x in g[14:18]], corners=[])
    for j in range(1, 5):
        c = re.match(r"^  corner c=(\d+) vertex=(\d+) point=(\S+) class=(\S+) pos=(\S+),(\S+),(\S+) turnDeg=(\S+) offset=(\S+) offsetOverShort=(\S+) faceMaxAngleDeg=(\S+) faces=(\S*)", lines[i + j])
        if not c:
            raise SystemExit("CLAUDE_FOLD_PARSE_FAIL " + lines[i + j][:120])
        cg = c.groups()
        faces = [tuple(int(v) for v in f.split("-")) for f in cg[11].split(";") if f]
        d["corners"].append(dict(c=int(cg[0]), vertex=int(cg[1]), point=cg[2], cls=cg[3], pos=[float(cg[4]), float(cg[5]), float(cg[6])],
                                 turnDeg=float(cg[7]), offset=float(cg[8]), offsetOverShort=float(cg[9]),
                                 faceMaxAngleDeg=float(cg[10]), faces=faces))
    details.append(d)

print("CLAUDE_FOLD run=%s wanted=%s diag=%.6f" % (os.path.basename(rundir), "%.6f" % wanted if wanted else "?", diag))
print("CLAUDE_FOLD region_failures=%s" % ", ".join("r%s:%s" % (a, b) for a, b in region_fails))
print("CLAUDE_FOLD quad_failures=%d (sign-test details=%d)" % (len(fails), len(details)))
for a, b, c in fails:
    print("  region=%s quad=%s reason=%s" % (a, b, c))
print("")
hdr = ("region quad signs crossing shortEdge length width aspect normalNorm faceMaxAngle(deg)  "
       "corner: vertex point class turnDeg offsetOverShort")
print(hdr)
for d in details:
    aspect = d["length"] / d["width"] if d["width"] > 0 else float("inf")
    worst = min(d["corners"], key=lambda k: k["turnDeg"])
    bend = max(k["faceMaxAngleDeg"] for k in d["corners"])
    print("%d %d %s %d %.5f %.5f %.5f %.2f %.3g %.2f  c%d v%d %s %s %.3f %.4f" % (
        d["region"], d["quad"], "".join("%+d" % s for s in d["signs"]), d["crossing"], d["shortEdge"], d["length"],
        d["width"], aspect, d["normalNorm"], bend, worst["c"], worst["vertex"], worst["point"], worst["cls"],
        worst["turnDeg"], worst["offsetOverShort"]))
for d in details:
    for k in d["corners"]:
        if k["turnDeg"] < 0:
            pass

# drawings: one panel per failing quad, in the quad's own plane, to scale
if details:
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    from matplotlib.patches import Polygon
    n_panels = len(details)
    cols = min(4, n_panels)
    rows = int(math.ceil(n_panels / cols))
    fig, axes = plt.subplots(rows, cols, figsize=(4.2 * cols, 4.6 * rows), squeeze=False)
    for ax in axes.ravel():
        ax.set_axis_off()
    for ax, d in zip(axes.ravel(), details):
        P = np.array([k["pos"] for k in sorted(d["corners"], key=lambda k: k["c"])])
        nvec = np.array(d["normal"])
        nvec = nvec / (np.linalg.norm(nvec) + 1e-300)
        e1 = P[1] - P[0]
        e1 = e1 - np.dot(e1, nvec) * nvec
        e1 = e1 / (np.linalg.norm(e1) + 1e-300)
        e2 = np.cross(nvec, e1)
        origin = P[0]
        def to2d(X):
            X = np.asarray(X) - origin
            return np.array([np.dot(X, e1), np.dot(X, e2)])
        # source faces under the quad, drawn in grey
        seen = set()
        for k in d["corners"]:
            for f in k["faces"]:
                if f in seen:
                    continue
                seen.add(f)
                tri = np.array([to2d(S[v]) for v in f])
                ax.add_patch(Polygon(tri, closed=True, facecolor="#eeeeee", edgecolor="#9ca3af", linewidth=0.8))
        Q = np.array([to2d(p) for p in P])
        ax.add_patch(Polygon(Q, closed=True, facecolor="#dbeafe", edgecolor="#1d4ed8", linewidth=1.6, alpha=0.85))
        for k in d["corners"]:
            q2 = to2d(k["pos"])
            bad = k["turnDeg"] < 0
            ax.plot(q2[0], q2[1], "o", color="#b91c1c" if bad else "#111827", markersize=5)
            ax.annotate("c%d %s\n%s\n%.2f deg" % (k["c"], k["cls"], k["point"], k["turnDeg"]), q2,
                        textcoords="offset points", xytext=(6, 6), fontsize=6.5,
                        color="#b91c1c" if bad else "#111827")
        allpts = np.vstack([Q] + [np.array([to2d(S[v]) for f in k["faces"] for v in f]) for k in d["corners"] if k["faces"]])
        lo, hi = allpts.min(axis=0), allpts.max(axis=0)
        pad = 0.25 * max(hi - lo)
        ax.set_xlim(lo[0] - pad, hi[0] + pad)
        ax.set_ylim(lo[1] - pad, hi[1] + pad)
        ax.set_aspect("equal")
        bar = wanted if wanted else d["shortEdge"]
        x0 = lo[0] - pad + 0.05 * (hi[0] - lo[0] + 2 * pad)
        y0 = lo[1] - pad + 0.06 * (hi[1] - lo[1] + 2 * pad)
        ax.plot([x0, x0 + bar], [y0, y0], color="#111827", linewidth=2)
        ax.text(x0, y0 - 0.02 * (hi[1] - lo[1] + 2 * pad), "scale bar = wanted %.4f" % bar, fontsize=6.5)
        ax.set_title("region %d quad %d  signs %s\nshort edge %.4f  L %.4f  W %.4f  L/W %.1f" % (
            d["region"], d["quad"], "".join("%+d" % s for s in d["signs"]), d["shortEdge"], d["length"], d["width"],
            d["length"] / d["width"] if d["width"] > 0 else float("inf")), fontsize=8)
    fig.suptitle("%s: failing quads, each in its own plane (grey: source faces under the quad; red: negative turn)" %
                 os.path.basename(rundir), fontsize=9)
    fig.tight_layout()
    fig.savefig(png, dpi=110)
    print("CLAUDE_FOLD_PNG " + png)
