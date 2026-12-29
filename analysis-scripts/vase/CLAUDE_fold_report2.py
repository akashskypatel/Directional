#!/usr/bin/env python3
# CLAUDE_fold_report2.py RUNDIR SOURCE_OFF [PNG] (scratch, round 17; supersedes CLAUDE_fold_report.py).
# Reads the print-only diagnostic (CLAUDE_QUAD_FAIL / CLAUDE_QUAD_DETAIL corner lines) and reports each distinct failing
# quad once (the exact and bounded attempts print the same quads; the count of attempts is shown). Face normals come from
# the source mesh's own vertex order (the diagnostic's canonical order flipped some faces, so its face angles are not used).
# Per quad: the four corners (class, signed turn in degrees, offset over the short edge), spike corners (|turn| > 150),
# edge lengths, length, width, aspect, bend under the quad (largest angle between a source face under it and the reference
# normal, and between two such faces). PNG: each quad in its own plane, to scale, with the source faces under it in grey.
import math
import os
import re
import sys
import importlib.util
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
_spec = importlib.util.spec_from_file_location("chk", os.path.join(HERE, "CLAUDE_ab_check.py"))
chk = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(chk)

rundir, source = sys.argv[1], sys.argv[2]
png = sys.argv[3] if len(sys.argv) > 3 else None
stdout = open(os.path.join(rundir, "stdout.txt")).read()
S, SF = chk.read_mesh(source)
FACE_OF = {}
for f in SF:
    FACE_OF.setdefault(frozenset(f), tuple(f))
diag = float(np.linalg.norm(S.max(axis=0) - S.min(axis=0)))
m = re.search(r"_r([0-9.]+)_", os.path.basename(rundir))
ratio = float(m.group(1)) if m else None
wanted = ratio * diag if ratio else None


def mesh_normal(ids):
    order = FACE_OF[frozenset(ids)]
    a, b, c = S[order[0]], S[order[1]], S[order[2]]
    n = np.cross(b - a, c - a)
    return n / (np.linalg.norm(n) + 1e-300)


lines = stdout.splitlines()
quads, attempts = {}, {}
for i, line in enumerate(lines):
    g = re.match(r"^CLAUDE_QUAD_DETAIL region=(\d+) quad=(\d+) signs=(-?\d),(-?\d),(-?\d),(-?\d) crossing=(\d) normal=(\S+),(\S+),(\S+) normalNorm=(\S+) shortEdge=(\S+) length=(\S+) width=(\S+) edges=(\S+),(\S+),(\S+),(\S+)", line)
    if not g:
        continue
    x = g.groups()
    key = (int(x[0]), int(x[1]))
    attempts[key] = attempts.get(key, 0) + 1
    if key in quads:
        continue
    d = dict(region=key[0], quad=key[1], signs=[int(v) for v in x[2:6]], crossing=int(x[6]),
             normal=np.array([float(v) for v in x[7:10]]), shortEdge=float(x[11]), length=float(x[12]),
             width=float(x[13]), edges=[float(v) for v in x[14:18]], corners=[])
    for j in range(1, 5):
        c = re.match(r"^  corner c=(\d+) vertex=(\d+) point=(\S+) class=(\S+) pos=(\S+),(\S+),(\S+) turnDeg=(\S+) offset=(\S+) offsetOverShort=(\S+) faceMaxAngleDeg=(\S+) faces=(\S*)", lines[i + j])
        if not c:
            raise SystemExit("CLAUDE_FOLD_PARSE_FAIL " + lines[i + j][:120])
        cg = c.groups()
        faces = [tuple(int(v) for v in f.split("-")) for f in cg[11].split(";") if f]
        d["corners"].append(dict(c=int(cg[0]), vertex=int(cg[1]), point=cg[2], cls=cg[3],
                                 pos=np.array([float(cg[4]), float(cg[5]), float(cg[6])]),
                                 turnDeg=float(cg[7]), offsetOverShort=float(cg[9]), faces=faces))
    d["corners"].sort(key=lambda k: k["c"])
    quads[key] = d

print("CLAUDE_FOLD2 run=%s wanted=%s diag=%.6f distinct_failing_quads=%d regions=%s" % (
    os.path.basename(rundir), "%.6f" % wanted if wanted else "?", diag, len(quads), sorted({k[0] for k in quads})))
print("CLAUDE_FOLD2 attempts_printed=%d (exact attempt and bounded retry print the same quads)" % sum(attempts.values()))
print("")
print("region quad signs cross | turnDeg c0 c1 c2 c3 | class c0..c3 | offset/short c0..c3 | spikes shortE  length  width  L/W | bend pair/ref (deg) | attempts")
rows = []
for key in sorted(quads):
    d = quads[key]
    nvec = d["normal"] / (np.linalg.norm(d["normal"]) + 1e-300)
    face_normals, bend_ref = [], 0.0
    for k in d["corners"]:
        for f in k["faces"]:
            fn = mesh_normal(f)
            face_normals.append(fn)
            bend_ref = max(bend_ref, math.degrees(math.acos(max(-1.0, min(1.0, abs(float(np.dot(fn, nvec))))))))
    bend_pair = 0.0
    for a in range(len(face_normals)):
        for b in range(a + 1, len(face_normals)):
            bend_pair = max(bend_pair, math.degrees(math.acos(max(-1.0, min(1.0, abs(float(np.dot(face_normals[a], face_normals[b]))))))))
    turns = [k["turnDeg"] for k in d["corners"]]
    offs = [k["offsetOverShort"] for k in d["corners"]]
    classes = [k["cls"] for k in d["corners"]]
    spikes = sum(1 for t in turns if abs(t) > 150.0)
    L = max((d["edges"][0] + d["edges"][2]) / 2.0, (d["edges"][1] + d["edges"][3]) / 2.0)
    W = min((d["edges"][0] + d["edges"][2]) / 2.0, (d["edges"][1] + d["edges"][3]) / 2.0)
    rows.append((key, d, L, W, spikes, bend_pair, bend_ref))
    print("%d %d %s %d | %s | %s | %s | %d %.5f %.5f %.5f %.1f | %.2f / %.2f | %d" % (
        key[0], key[1], "".join("%+d" % s for s in d["signs"]), d["crossing"],
        " ".join("%+.2f" % t for t in turns), " ".join(classes), " ".join("%+.3f" % o for o in offs),
        spikes, d["shortEdge"], L, W, L / W if W > 0 else float("inf"), bend_pair, bend_ref, attempts[key]))
if wanted:
    print("CLAUDE_FOLD2 wanted edge %.6f; shortEdge/wanted per failing quad: %s" % (
        wanted, " ".join("%.3f" % (r[1]["shortEdge"] / wanted) for r in rows)))

if png and rows:
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    from matplotlib.patches import Polygon
    cols = min(4, len(rows))
    nrows = int(math.ceil(len(rows) / cols))
    fig, axes = plt.subplots(nrows, cols, figsize=(4.4 * cols, 4.7 * nrows), squeeze=False)
    for ax in axes.ravel():
        ax.set_axis_off()
    for ax, (key, d, L, W, spikes, bend_pair, bend_ref) in zip(axes.ravel(), rows):
        P = np.array([k["pos"] for k in d["corners"]])
        nvec = d["normal"] / (np.linalg.norm(d["normal"]) + 1e-300)
        e1 = P[1] - P[0]
        e1 = e1 - np.dot(e1, nvec) * nvec
        e1 = e1 / (np.linalg.norm(e1) + 1e-300)
        e2 = np.cross(nvec, e1)
        origin = P[0]

        def to2d(X):
            v = np.asarray(X) - origin
            return np.array([np.dot(v, e1), np.dot(v, e2)])
        seen = set()
        for k in d["corners"]:
            for f in k["faces"]:
                if f in seen:
                    continue
                seen.add(f)
                tri = np.array([to2d(S[v]) for v in f])
                ax.add_patch(Polygon(tri, closed=True, facecolor="#eeeeee", edgecolor="#9ca3af", linewidth=0.7))
        Q = np.array([to2d(p) for p in P])
        ax.add_patch(Polygon(Q, closed=True, facecolor="#dbeafe", edgecolor="#1d4ed8", linewidth=1.4, alpha=0.8))
        for k in d["corners"]:
            q2 = to2d(k["pos"])
            bad = k["turnDeg"] < 0 or abs(k["turnDeg"]) > 150
            ax.plot(q2[0], q2[1], "o", color="#b91c1c" if bad else "#111827", markersize=4)
            ax.annotate("c%d %s\n%+.1f deg" % (k["c"], k["cls"], k["turnDeg"]), q2, textcoords="offset points",
                        xytext=(5, 5), fontsize=6, color="#b91c1c" if bad else "#111827")
        pts = np.vstack([Q] + [np.array([to2d(S[v]) for f in k["faces"] for v in f]) for k in d["corners"]])
        lo, hi = pts.min(axis=0), pts.max(axis=0)
        pad = 0.15 * float(max(hi - lo))
        ax.set_xlim(lo[0] - pad, hi[0] + pad)
        ax.set_ylim(lo[1] - pad, hi[1] + pad)
        ax.set_aspect("equal")
        bar = wanted if wanted else d["shortEdge"]
        x0, y0 = lo[0] - pad + 0.04 * (hi[0] - lo[0] + 2 * pad), lo[1] - pad + 0.04 * (hi[1] - lo[1] + 2 * pad)
        ax.plot([x0, x0 + bar], [y0, y0], color="#111827", linewidth=2)
        ax.text(x0, y0 + 0.012 * (hi[1] - lo[1] + 2 * pad), "bar = wanted %.4f" % bar, fontsize=6)
        ax.set_title("region %d quad %d  signs %s\nshort %.4f  L %.4f  W %.4f  spikes %d  bend %.1f deg" % (
            key[0], key[1], "".join("%+d" % s for s in d["signs"]), d["shortEdge"], L, W, spikes, bend_pair), fontsize=7)
    fig.suptitle("%s: failing quads, each in its own plane, to scale (grey: source faces under the quad)" %
                 os.path.basename(rundir), fontsize=8)
    fig.tight_layout()
    fig.savefig(png, dpi=110)
    print("CLAUDE_FOLD2_PNG " + png)
