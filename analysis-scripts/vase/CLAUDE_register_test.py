#!/usr/bin/env python3
# CLAUDE_register_test.py RUNDIR FAILING_REGIONS... (scratch, round 17). For each four-sided region, the two long sides
# (more divisions) are paired across the strip: side 0 with side 2 reversed, side 1 with side 3 reversed. Rung k joins
# side point k of the first side to the paired point of the second. The register offset is the difference of the two
# arc-length fractions (times the mean side length); the rung width is the distance between the paired points.
# Reports the largest offset over width (dart test) per region, and the failing regions for comparison.
import os
import re
import subprocess
import sys
import numpy as np

rundir = sys.argv[1]
failing = {int(x) for x in sys.argv[2:]}
here = os.path.dirname(os.path.abspath(__file__))
out = open(os.path.join(rundir, "stdout.txt")).read().splitlines()
entries, counts = {}, {}
for ln in out:
    m = re.match(r"CLAUDE_RIM region=(\d+) j=(\d+) vertex=(-?\d+) side=(-?\d+) corner=(\d+) pos=(\S+),(\S+),(\S+)", ln)
    if m:
        key = (int(m.group(1)), int(m.group(2)))
        if key not in entries:
            entries[key] = np.array([float(m.group(6)), float(m.group(7)), float(m.group(8))])
    m = re.match(r"CLAUDE_REGION_SIDES region=(\d+) counts=(\d+),(\d+),(\d+),(\d+)", ln)
    if m:
        counts[int(m.group(1))] = [int(m.group(i)) for i in range(2, 6)]
bnd = {}
for (r, j), p in entries.items():
    bnd.setdefault(r, {})[j] = p
print("CLAUDE_REG run=%s" % os.path.basename(rundir))
print("region  fail  pair(sides)  divisions  meanLen   maxOffset/width  at_k  maxOffset   minWidth   width_at_maxOffset")
rows = []
for r in sorted(counts):
    c = counts[r]
    n = sum(c)
    js = sorted(bnd.get(r, {}))
    if len(js) != n or n == 0:
        continue
    s = [0, c[0], c[0] + c[1], c[0] + c[1] + c[2]]
    def side_pts(k):
        i0 = s[k]
        i1 = s[k + 1] if k < 3 else n
        return [bnd[r][js[i]] for i in range(i0, i1)], bnd[r][js[(i1) % n]]
    best = None
    for a, b in ((0, 2), (1, 3)):
        if c[a] < 3 or c[b] < 3:
            continue
        Pa, endA = side_pts(a)
        Pb, endB = side_pts(b)
        Pa_full = Pa + [endA]
        Pb_full = Pb + [endB]
        La = sum(float(np.linalg.norm(Pa_full[i + 1] - Pa_full[i])) for i in range(len(Pa_full) - 1))
        Lb = sum(float(np.linalg.norm(Pb_full[i + 1] - Pb_full[i])) for i in range(len(Pb_full) - 1))
        if La == 0 or Lb == 0:
            continue
        # cumulative fractions along each side (from its start)
        fa = np.concatenate([[0.0], np.cumsum([float(np.linalg.norm(Pa_full[i + 1] - Pa_full[i])) for i in range(len(Pa_full) - 1)])]) / La
        fb = np.concatenate([[0.0], np.cumsum([float(np.linalg.norm(Pb_full[i + 1] - Pb_full[i])) for i in range(len(Pb_full) - 1)])]) / Lb
        # side b runs against side a across the strip: its point k pairs with the point at fraction 1 - fa[k] on b
        m = len(Pa)
        offsets, widths = [], []
        for k in range(m):
            target = 1.0 - fa[k]
            idx = int(np.argmin(np.abs(fb[:len(Pb)] - target)))
            pb = Pb[idx]
            offsets.append(abs(fa[k] - (1.0 - fb[idx])) * 0.5 * (La + Lb))
            widths.append(float(np.linalg.norm(Pa[k] - pb)))
        offsets = np.array(offsets)
        widths = np.array(widths)
        ratio = offsets / np.maximum(widths, 1e-12)
        kmax = int(np.argmax(ratio))
        cand = (float(ratio[kmax]), a, b, kmax, float(offsets[kmax]), float(widths.min()), float(widths[kmax]), 0.5 * (La + Lb) / m)
        if best is None or cand[0] > best[0]:
            best = cand
    if best is None:
        continue
    rows.append((r, best))
    ratio, a, b, kmax, off, wmin, wat, meanlen = best
    print("%6d  %4s  (%d,%d)  %4d/%-4d  %.4f  %15.2f  %4d  %.5f  %.5f  %.5f" % (
        r, "FAIL" if r in failing else "-", a, b, c[a], c[b], meanlen, ratio, kmax, off, wmin, wat))
