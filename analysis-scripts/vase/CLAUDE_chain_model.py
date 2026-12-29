#!/usr/bin/env python3
"""CLAUDE_chain_model.py MESH.off RATIO STOPS(comma vertex ids or 'none') (scratch; a model, not the producer).
Cuts the boundary loop at the stop vertices (every loop vertex in STOPS). Unchained = every loop edge is its own span.
Chained = each span between stops. Count n = max(1, round_half_even(L/h)) with h = RATIO * bbox diagonal.
Quad breakpoints: k*L/n along the span polyline (equal arc length, as the producer spaces them for uniform h).
Reports per span L, n, spacing L/n in units of h, the largest distance from the span polyline to a quad edge
(absolute and as a fraction of h), and the largest turning angle passed over inside a quad edge."""
import sys
from collections import Counter, defaultdict
import numpy as np

tok = open(sys.argv[1]).read().split()
ratio = float(sys.argv[2])
stops_arg = sys.argv[3]
nv, nf = int(tok[1]), int(tok[2])
V = np.array([float(x) for x in tok[4:4 + 3 * nv]]).reshape(nv, 3)
pos = 4 + 3 * nv; F = []
for _ in range(nf):
    k = int(tok[pos]); F.append([int(x) for x in tok[pos + 1:pos + 1 + k]]); pos += 1 + k
diag = float(np.linalg.norm(V.max(axis=0) - V.min(axis=0)))
h = ratio * diag
use = Counter()
for f in F:
    for a, b in zip(f, f[1:] + f[:1]):
        use[(min(a, b), max(a, b))] += 1
adj = defaultdict(list)
for (a, b), c in use.items():
    if c == 1: adj[a].append(b); adj[b].append(a)
start = min(adj); loop = [start]; prev = None; cur = start
while True:
    nxt = [v for v in adj[cur] if v != prev]
    nxt = [v for v in nxt if v != start or len(loop) == len(adj)]
    if not nxt or nxt[0] == start: break
    prev, cur = cur, nxt[0]
    if cur == start: break
    loop.append(cur)
n = len(loop)
P = V[loop]
seg = np.roll(P, -1, axis=0) - P
seglen = np.linalg.norm(seg, axis=1)
cum = np.concatenate([[0.0], np.cumsum(seglen)])
total = cum[-1]
def round_half_even(x):
    return int(round(x))  # Python round is half-to-even
stops = set() if stops_arg == 'none' else {int(s) for s in stops_arg.split(',')}
stop_idx = [i for i, v in enumerate(loop) if v in stops]
print(f'h={h:.4f} loop_n={n} length={total:.4f} length/h={total/h:.2f} stops_on_loop={len(stop_idx)} of {len(stops)} given')
if stops and len(stop_idx) < len(stops):
    print('  stops not on loop:', sorted(stops - {loop[i] for i in stop_idx}))
if not stop_idx:
    spans = [list(range(n)) + [0]]  # one closed span from vertex 0 around to 0
    spans = [(0, n)]  # positions along loop as (start_index, edge count)
else:
    spans = []
    s0 = stop_idx
    for k, i in enumerate(s0):
        j = s0[(k + 1) % len(s0)]
        cnt = (j - i) % n or n
        spans.append((i, cnt))
rows = []; worst_dist = (0.0, None); worst_angle = (0.0, None); total_quads = 0
for i, cnt in spans:
    idx = [(i + t) % n for t in range(cnt + 1)]
    pts = V[[loop[t] for t in idx]]
    s = np.concatenate([[0.0], np.cumsum(np.linalg.norm(np.diff(pts, axis=0), axis=1))])
    L = s[-1]
    k = max(1, round_half_even(L / h))
    total_quads += k
    spacing = L / k
    bp = np.linspace(0.0, L, k + 1)
    # turning angle at each interior polyline vertex of the span (between its two incident edges)
    e = np.diff(pts, axis=0)
    turns = [np.degrees(np.arctan2(np.linalg.norm(np.cross(e[t - 1], e[t])), np.dot(e[t - 1], e[t]))) for t in range(1, len(e))]
    span_max_d = 0.0; span_max_a = 0.0
    for q in range(k):
        a_s, b_s = bp[q], bp[q + 1]
        A, B = np.interp(a_s, s, pts[:, 0]), None
        def at(x):
            return np.array([np.interp(x, s, pts[:, c]) for c in range(3)])
        A, B = at(a_s), at(b_s)
        d = B - A; dd = float(np.dot(d, d))
        for t in range(1, len(pts) - 1):
            if a_s + 1e-12 < s[t] < b_s - 1e-12:
                w = 0.0 if dd == 0 else float(np.clip(np.dot(pts[t] - A, d) / dd, 0.0, 1.0))
                dist = float(np.linalg.norm(pts[t] - (A + w * d)))
                span_max_d = max(span_max_d, dist)
                span_max_a = max(span_max_a, turns[t - 1])
    rows.append((loop[i], cnt, L, k, spacing / h, span_max_d, span_max_d / h, span_max_a))
    if span_max_d > worst_dist[0]: worst_dist = (span_max_d, loop[i])
    if span_max_a > worst_angle[0]: worst_angle = (span_max_a, loop[i])
print(f'spans={len(rows)} total_rim_quads={total_quads} (sum of counts)')
print('start_vertex edges  L        n  spacing/h  maxdist   maxdist/h  max_turn_passed_deg')
for r in rows:
    print(f'{r[0]:>12} {r[1]:>5} {r[2]:.4f} {r[3]:>3}  {r[4]:8.3f}  {r[5]:.5f}  {r[6]:8.4f}  {r[7]:8.2f}')
print(f'WORST maxdist={worst_dist[0]:.5f} ({worst_dist[0]/h:.4f} h) at span starting vertex {worst_dist[1]}; '
      f'WORST turn passed={worst_angle[0]:.2f} deg at span starting vertex {worst_angle[1]}')
