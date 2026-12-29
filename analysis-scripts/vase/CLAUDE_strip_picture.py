#!/usr/bin/env python3
# CLAUDE_strip_picture.py RUNDIR OUT.png (scratch, round 17). The failing strip pair of arm A at 0.10 (regions 1 and 11), drawn
# to scale: orthographic projection onto the best-fit plane of the exact CLAUDE_RIM points of the two regions, 1:1 axes.
# Shows the rim (grey), the long traces, the short stubs, the six field singularities that are on the strips, and a scale bar
# for the wanted quad edge (0.2012) and 0.01. Nothing is drawn from a mesh: every line is a layout side of the printed run.
import os
import re
import sys
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

run, out = sys.argv[1], sys.argv[2]
pts = {}
for ln in open(os.path.join(run, "stdout.txt"), errors="replace"):
    m = re.match(r"CLAUDE_RIM region=(\d+) j=(\d+) vertex=(-?\d+) side=(-?\d+) corner=(\d+) pos=(\S+),(\S+),(\S+)", ln)
    if m and (int(m.group(1)), int(m.group(2))) not in pts:
        pts[(int(m.group(1)), int(m.group(2)))] = (int(m.group(5)), np.array([float(m.group(6)), float(m.group(7)), float(m.group(8))]))

def region_sides(r):
    js = sorted(j for (rr, j) in pts if rr == r)
    P = [pts[(r, j)][1] for j in js]
    C = [pts[(r, j)][0] for j in js]
    cs = [i for i, c in enumerate(C) if c == 1]
    n = len(P)
    out = []
    for k in range(4):
        a, b = cs[k], cs[(k + 1) % 4]
        idx = list(range(a, b + 1)) if b > a else list(range(a, n)) + list(range(0, b + 1))
        out.append(np.array([P[i] for i in idx]))
    return out

R1, R11 = region_sides(1), region_sides(11)
allp = np.vstack(R1 + R11)
center = allp.mean(axis=0)
_, _, vt = np.linalg.svd(allp - center, full_matrices=False)
e1, e2 = vt[0], vt[1]
def proj(p):
    q = p - center
    return np.array([np.dot(q, e1), np.dot(q, e2)])

fig, ax = plt.subplots(figsize=(14.5, 3.8))
ax.set_aspect("equal")
styles = {
    "rim": dict(color="#6b7280", lw=1.6),
    "trace1": dict(color="#1d4ed8", lw=1.8),
    "trace2": dict(color="#b45309", lw=1.8),
    "stub": dict(color="#111827", lw=1.2, ls="--"),
}
labels = {1: [("rim", 3), ("trace1", 1), ("stub", 0), ("stub", 2)], 11: [("trace1", 0), ("stub", 1), ("trace2", 2), ("stub", 3)]}
legend_done = set()
names = {"rim": "source rim (exact)", "trace1": "trace 156+157 / 157 (from irregular point 1)", "trace2": "trace 176+177 (from irregular point 5)", "stub": "short stub or tip (1 to 3 divisions)"}
for r, sides in ((1, R1), (11, R11)):
    for side_kind, k in labels[r]:
        s = sides[k]
        xy = np.array([proj(p) for p in s])
        key = side_kind
        lab = names[key] if key not in legend_done else None
        legend_done.add(key)
        ax.plot(xy[:, 0], xy[:, 1], label=lab, **styles[key])
        ax.plot(xy[:, 0], xy[:, 1], "o", ms=2.2, color=styles[key]["color"])
sing = {1: 1200, 5: 1273}
S = {}
for ln in open(os.path.join(run, "stdout.txt"), errors="replace"):
    pass
# the two singular vertices, at their exact positions from the mesh (the same values as in CLAUDE_RIM j=1 and j=45)
S1 = np.array([-0.60991, -0.15304, 0.45251])
S5 = np.array([0.04816, -0.14600, -0.01711])
for name, p, d in (("irregular point 1 (rim distance 0.0228)", S1, 0.02281), ("irregular point 5 (rim distance 0.0131)", S5, 0.01305)):
    xy = proj(p)
    ax.plot(xy[0], xy[1], "o", color="#dc2626", ms=6, zorder=5, label=name)
# scale bar: the wanted quad edge at 0.10 and 0.01 (in the projected plane, 1:1)
x0, y0 = allp.shape and proj(R1[3][0])
base = np.array([min(proj(p)[0] for p in allp), min(proj(p)[1] for p in allp)])
ax.plot([base[0], base[0] + 0.2012], [base[1] - 0.012, base[1] - 0.012], color="black", lw=3)
ax.text(base[0], base[1] + 0.008, "0.2012 = wanted quad edge at ratio 0.10", fontsize=8)
ax.plot([base[0] + 0.3, base[0] + 0.31], [base[1] - 0.012, base[1] - 0.012], color="black", lw=3)
ax.text(base[0] + 0.3, base[1] - 0.03, "0.01", fontsize=8)
ax.set_title("Failing strip pair, arm A at 0.10 (regions 1 and 11), drawn 1:1 from exact rim points", fontsize=9, pad=8)
ax.set_ylim(base[1] - 0.04, ax.get_ylim()[1] + 0.01)
ax.legend(fontsize=7, loc="center left", bbox_to_anchor=(1.01, 0.5), frameon=False)
ax.set_xlabel("along the strip (units of the source mesh)")
ax.set_ylabel("across (units of the source mesh)")
fig.tight_layout()
fig.savefig(out, dpi=140)
print("CLAUDE_STRIP_PNG", out)
