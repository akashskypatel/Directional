#!/usr/bin/env python3
# CLAUDE_kink_test.py RUNDIR (scratch, round 17). For each failing quad corner that lies on a side (class side*), finds the
# matching boundary point of its region (by position) and reports the turn of that side's own polyline at the point,
# measured with the quad's reference normal, next to the quad's corner turn. A corner whose quad turn matches the side's
# own turn is inherited from the side geometry, not created by the quad.
import os
import re
import sys
import numpy as np

rundir = sys.argv[1]
out = open(os.path.join(rundir, "stdout.txt")).read().splitlines()
entries = {}
for ln in out:
    m = re.match(r"CLAUDE_RIM region=(\d+) j=(\d+) vertex=(-?\d+) side=(-?\d+) corner=(\d+) pos=(\S+),(\S+),(\S+)", ln)
    if m:
        key = (int(m.group(1)), int(m.group(2)))
        if key not in entries:
            entries[key] = (int(m.group(4)), np.array([float(m.group(6)), float(m.group(7)), float(m.group(8))]))
quads = []
i = 0
while i < len(out):
    m = re.match(r"^CLAUDE_QUAD_DETAIL region=(\d+) quad=(\d+) signs=\S+ crossing=\S+ normal=(\S+),(\S+),(\S+)", out[i])
    if m and not any(q[0] == int(m.group(1)) and q[1] == int(m.group(2)) for q in quads):
        n = np.array([float(m.group(3)), float(m.group(4)), float(m.group(5))])
        corners = []
        for j in range(1, 5):
            c = re.match(r"^  corner c=(\d+) vertex=\S+ point=\S+ class=(\S+) pos=(\S+),(\S+),(\S+) turnDeg=(\S+)", out[i + j])
            corners.append((int(c.group(1)), c.group(2), np.array([float(c.group(3)), float(c.group(4)), float(c.group(5))]), float(c.group(6))))
        quads.append((int(m.group(1)), int(m.group(2)), n / np.linalg.norm(n), corners))
    i += 1
def turn_at(p_prev, p, p_next, n):
    a, b = p - p_prev, p_next - p
    return float(np.degrees(np.arctan2(np.dot(np.cross(a, b), n), np.dot(a, b))))
print("CLAUDE_KINK run=%s" % os.path.basename(rundir))
print("region quad corner class quadTurn sideTurn(same point, side's own polyline) match")
for r, q, n, corners in quads:
    for c, cls, p, t in corners:
        if not cls.startswith("side"):
            continue
        best = None
        for (rr, j), (side, pos) in entries.items():
            if rr != r:
                continue
            d = float(np.linalg.norm(pos - p))
            if best is None or d < best[0]:
                best = (d, j, side, pos)
        if best is None or best[0] > 1e-9:
            print("%6d %4d   c%d %-6s %8.2f   (point not matched: %.2e)" % (r, q, c, cls, t, best[0] if best else -1))
            continue
        d, j, side, pos = best
        js = sorted(jj for (rr, jj) in entries if rr == r)
        pos_by_j = {jj: entries[(r, jj)][1] for jj in js}
        idx = js.index(j)
        prev_p = pos_by_j[js[idx - 1]]
        next_p = pos_by_j[js[(idx + 1) % len(js)]]
        st = turn_at(prev_p, pos, next_p, n)
        print("%6d %4d   c%d %-6s %8.2f %12.2f   %s" % (r, q, c, cls, t, st, "same sign" if (st < 0) == (t < 0) else "opposite"))
