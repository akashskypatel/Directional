#!/usr/bin/env python3
# CLAUDE_fold_accounting.py RUNDIR SOURCE_OFF (scratch, round 17). Counts from one diagnostic run:
# preferred total vs balanced total over all spans, spans clamped to one division, and how many
# source boundary vertices appear as layout rim points (CLAUDE_RIM lines).
import importlib.util
import os
import re
import sys
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
_spec = importlib.util.spec_from_file_location("chk", os.path.join(HERE, "CLAUDE_ab_check.py"))
chk = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(chk)

rundir, source = sys.argv[1], sys.argv[2]
err = open(os.path.join(rundir, "stderr.txt")).read().splitlines()
out = open(os.path.join(rundir, "stdout.txt")).read().splitlines()
pref, cnt = {}, {}
for ln in err:
    m = re.match(r"CLAUDE_SPAN_PREF arc=(\d+) metric=(\S+) preferred=(\d+)", ln)
    if m and int(m.group(1)) not in pref:
        pref[int(m.group(1))] = int(m.group(3))
    m = re.match(r"CLAUDE_SPAN_COUNT arc=(\d+) preferred=(\d+) count=(\d+) outcome=(\d+)", ln)
    if m and int(m.group(1)) not in cnt:
        cnt[int(m.group(1))] = int(m.group(3))
arcs = sorted(set(pref) & set(cnt))
P = sum(pref[a] for a in arcs)
C = sum(cnt[a] for a in arcs)
ones = [a for a in arcs if pref[a] == 1]
moved = [a for a in arcs if cnt[a] != pref[a]]
print("CLAUDE_ACC run=%s spans=%d preferred_total=%d balanced_total=%d change=%+d" % (
    os.path.basename(rundir), len(arcs), P, C, C - P))
print("CLAUDE_ACC spans_with_preferred_1=%d  spans_moved_by_balance=%d  moved_up=%d moved_down=%d" % (
    len(ones), len(moved), sum(1 for a in moved if cnt[a] > pref[a]), sum(1 for a in moved if cnt[a] < pref[a])))
print("CLAUDE_ACC largest_moves: " + ", ".join("arc %d %d->%d" % (a, pref[a], cnt[a]) for a in
      sorted(moved, key=lambda a: -abs(cnt[a] - pref[a]))[:8]))
S, SF = chk.read_mesh(source)
edge_faces = defaultdict(int)
for f in SF:
    for i in range(3):
        e = tuple(sorted((int(f[i]), int(f[(i + 1) % 3]))))
        edge_faces[e] += 1
bverts = set()
for (a, b), n in edge_faces.items():
    if n == 1:
        bverts.add(a)
        bverts.add(b)
rim_pts = set()
for ln in out:
    m = re.match(r"CLAUDE_RIM region=(\d+) j=(\d+) vertex=(-?\d+) side=(\S+)", ln)
    if m and int(m.group(3)) >= 0:
        rim_pts.add(int(m.group(3)))
print("CLAUDE_ACC source_boundary_vertices=%d  layout_rim_vertices_seen=%d  boundary_vertices_missing=%d" % (
    len(bverts), len(rim_pts & bverts), len(bverts - rim_pts)))
