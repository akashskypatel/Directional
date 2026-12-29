#!/usr/bin/env python3
# CLAUDE_side_lengths2.py RUNDIR (scratch, round 17; supersedes tools/superseded/CLAUDE_side_lengths_v1_wrong_closing.py).
# Each side of a four-sided region is the boundary entries from its start up to (not including) the next side's start,
# plus that next start as the closing point. The dump prints every boundary entry once per check attempt (exact and
# bounded), so entries are de-duplicated by j (first attempt). The vertex= field is a disc-local index, not a source id.
import os
import re
import sys
from collections import defaultdict
import numpy as np

rundir = sys.argv[1]
out = open(os.path.join(rundir, "stdout.txt")).read().splitlines()
entries = {}
for ln in out:
    m = re.match(r"CLAUDE_RIM region=(\d+) j=(\d+) vertex=(-?\d+) side=(-?\d+) corner=(\d+) pos=(\S+),(\S+),(\S+)", ln)
    if m:
        key = (int(m.group(1)), int(m.group(2)))
        if key not in entries:
            entries[key] = np.array([float(m.group(6)), float(m.group(7)), float(m.group(8))])
starts, counts = {}, {}
for ln in out:
    m = re.match(r"CLAUDE_REGION_SIDES region=(\d+) counts=(\d+),(\d+),(\d+),(\d+)", ln)
    if m:
        counts[int(m.group(1))] = [int(m.group(i)) for i in range(2, 6)]
sidestart = {}
for ln in out:
    m = re.match(r"CLAUDE_RIM region=(\d+) j=(\d+) vertex=\S+ side=(\d+) corner=(\d+)", ln)
    if m:
        pass
bnd = defaultdict(dict)
for (r, j), p in entries.items():
    bnd[r][j] = p
print("CLAUDE_SIDELEN2 run=%s (de-duplicated by region and boundary index)" % os.path.basename(rundir))
print("region side divisions length  length/division  end-to-start check")
summary = {}
for r in sorted(counts):
    js = sorted(bnd[r])
    n = len(js)
    cnt = counts[r]
    # side k starts at the boundary index where the cumulative count of sides before it is reached
    s_idx = [0, cnt[0], cnt[0] + cnt[1], cnt[0] + cnt[1] + cnt[2]]
    lens = []
    for k in range(4):
        i0 = s_idx[k]
        i1 = (s_idx[k + 1] if k < 3 else n)
        seg = [js[i % n] for i in range(i0, i1 + 1)]
        L = 0.0
        for a, b in zip(seg[:-1], seg[1:]):
            L += float(np.linalg.norm(bnd[r][b] - bnd[r][a]))
        lens.append(L)
        print("%6d %4d %9d %8.5f %14s" % (r, k, cnt[k], L, ("%.5f" % (L / cnt[k])) if cnt[k] else "-"))
    summary[r] = (cnt, lens)
    print("        perimeter %.5f, entries %d (expected %d)" % (sum(lens), n, sum(cnt)))
print("CLAUDE_SIDELEN2 sides with length below 0.005:", sum(1 for r in summary for L in summary[r][1] if L < 0.005))
