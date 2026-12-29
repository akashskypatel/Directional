#!/usr/bin/env python3
# CLAUDE_strip_width.py RUNDIR WANTED (scratch, round 17). Width of every four-sided region of one diagnostic run:
# the distance from each point of one side to the opposite side's polyline (exact point-to-segment), for both opposite
# pairs. Reports the smallest and median width, the length fraction thinner than WANTED/2, and whether the region fails.
import os
import re
import sys
from collections import defaultdict
import numpy as np

run, wanted = sys.argv[1], float(sys.argv[2])
pts = {}
for ln in open(os.path.join(run, "stdout.txt"), errors="replace"):
    m = re.match(r"CLAUDE_RIM region=(\d+) j=(\d+) vertex=(-?\d+) side=(-?\d+) corner=(\d+) pos=(\S+),(\S+),(\S+)", ln)
    if m and (int(m.group(1)), int(m.group(2))) not in pts:
        pts[(int(m.group(1)), int(m.group(2)))] = (int(m.group(5)), np.array([float(m.group(6)), float(m.group(7)), float(m.group(8))]))
counts = {}
for ln in open(os.path.join(run, "stdout.txt"), errors="replace"):
    m = re.match(r"CLAUDE_REGION_SIDES region=(\d+) counts=(\S+)", ln)
    if m and int(m.group(1)) not in counts:
        counts[int(m.group(1))] = m.group(2)
failing = set()
for ln in open(os.path.join(run, "stdout.txt"), errors="replace"):
    m = re.match(r"CLAUDE_REGION_FAIL region=(\d+)", ln)
    if m:
        failing.add(int(m.group(1)))
regions = sorted({r for r, _ in pts})

def seg_dist(p, a, b):
    ab = b - a
    den = np.dot(ab, ab)
    t = 0.0 if den == 0 else np.clip(np.dot(p - a, ab) / den, 0.0, 1.0)
    return np.linalg.norm(p - (a + t * ab))

def polyline_dist(p, poly):
    return min(seg_dist(p, poly[i], poly[i + 1]) for i in range(len(poly) - 1)) if len(poly) > 1 else np.linalg.norm(p - poly[0])

print("CLAUDE_WIDTH run=%s wanted=%.4f" % (os.path.basename(run), wanted))
for r in regions:
    js = sorted(j for (rr, j) in pts if rr == r)
    P = [pts[(r, j)][1] for j in js]
    C = [pts[(r, j)][0] for j in js]
    corners = [i for i, c in enumerate(C) if c == 1]
    if len(corners) != 4:
        print("  region=%d corners=%d (not four-sided in this print)" % (r, len(corners)))
        continue
    n = len(P)
    sides = []
    for k in range(4):
        a = corners[k]
        b = corners[(k + 1) % 4]
        idx = list(range(a, b + 1)) if b > a else list(range(a, n)) + list(range(0, b + 1))
        sides.append([P[i] for i in idx])
    lens = [sum(np.linalg.norm(s[i + 1] - s[i]) for i in range(len(s) - 1)) for s in sides]
    divs = [len(s) - 1 for s in sides]
    best = None
    for (sa, sb) in ((0, 2), (1, 3)):
        A, B = sides[sa], sides[sb]
        dA = [polyline_dist(p, B) for p in A]
        dB = [polyline_dist(p, A) for p in B]
        d_all = np.array(dA + dB)
        # length fraction of side A thinner than wanted/2 (each segment weighted by length, midpoint distance)
        seg_len = []
        seg_thin = []
        for i in range(len(A) - 1):
            mid = 0.5 * (A[i] + A[i + 1])
            seg_len.append(np.linalg.norm(A[i + 1] - A[i]))
            seg_thin.append(polyline_dist(mid, B) < 0.5 * wanted)
        frac = sum(l for l, t in zip(seg_len, seg_thin) if t) / max(sum(seg_len), 1e-12)
        rec = (float(d_all.min()), float(np.median(d_all)), frac, sa, sb)
        if best is None or rec[0] < best[0]:
            best = rec
    tag = "FAIL" if r in failing else "pass"
    print("  region=%d %s counts=%s lengths=%s min_width=%.4f (%.3f wanted) median_width=%.4f (%.3f wanted) thin_length_fraction=%.2f pair=%d/%d" % (
        r, tag, counts.get(r, "?"), ",".join("%.3f" % l for l in lens), best[0], best[0] / wanted, best[1], best[1] / wanted, best[2], best[3], best[4]))
