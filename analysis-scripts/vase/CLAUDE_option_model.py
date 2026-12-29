#!/usr/bin/env python3
"""CLAUDE_option_model.py MESH.off RATIO STOPS THETA_DEG DIST_FRACTION (scratch model, not the producer).
Greedy option (ii): from each stop, extend a span edge by edge while every bend passed over is below THETA and the
span's chord deviation (uniform arc-length breakpoints, n = max(1, round_half_even(L/h))) stays <= DIST_FRACTION * h.
Option (i) = THETA 180 and DIST huge (chains across every bend, the same rule as the unchained count check).
Prints spans, total quads, worst chord deviation (absolute and /h), worst bend passed over."""
import sys
from collections import Counter, defaultdict
import numpy as np

tok = open(sys.argv[1]).read().split()
ratio = float(sys.argv[2]); stops = {int(s) for s in sys.argv[3].split(',')}
theta = float(sys.argv[4]); dfrac = float(sys.argv[5])
nv, nf = int(tok[1]), int(tok[2])
V = np.array([float(x) for x in tok[4:4 + 3 * nv]]).reshape(nv, 3)
pos = 4 + 3 * nv; F = []
for _ in range(nf):
    k = int(tok[pos]); F.append([int(x) for x in tok[pos + 1:pos + 1 + k]]); pos += 1 + k
diag = float(np.linalg.norm(V.max(axis=0) - V.min(axis=0))); h = ratio * diag
use = Counter()
for f in F:
    for a, b in zip(f, f[1:] + f[:1]): use[(min(a, b), max(a, b))] += 1
adj = defaultdict(list)
for (a, b), c in use.items():
    if c == 1: adj[a].append(b); adj[b].append(a)
start = min(adj); loop = [start]; prev = None; cur = start
while True:
    nxt = [v for v in adj[cur] if v != prev]
    if not nxt or nxt[0] == start: break
    prev, cur = cur, nxt[0]; loop.append(cur)
n = len(loop)
def span_eval(i, cnt):
    idx = [(i + t) % n for t in range(cnt + 1)]
    pts = V[[loop[t] for t in idx]]
    e = np.diff(pts, axis=0)
    s = np.concatenate([[0.0], np.cumsum(np.linalg.norm(e, axis=1))]); L = s[-1]
    k = max(1, int(round(L / h)))
    bp = np.linspace(0.0, L, k + 1)
    at = lambda x: np.array([np.interp(x, s, pts[:, c]) for c in range(3)])
    turns = [np.degrees(np.arctan2(np.linalg.norm(np.cross(e[t - 1], e[t])), np.dot(e[t - 1], e[t]))) for t in range(1, len(e))]
    worst_d = 0.0; worst_a = 0.0
    for q in range(k):
        A, B = at(bp[q]), at(bp[q + 1]); d = B - A; dd = float(np.dot(d, d))
        for t in range(1, len(pts) - 1):
            if bp[q] + 1e-12 < s[t] < bp[q + 1] - 1e-12:
                w = 0.0 if dd == 0 else float(np.clip(np.dot(pts[t] - A, d) / dd, 0, 1))
                worst_d = max(worst_d, float(np.linalg.norm(pts[t] - (A + w * d))))
                worst_a = max(worst_a, turns[t - 1])
    return k, L, worst_d, worst_a
spans = []
visited_stops = sorted(i for i, v in enumerate(loop) if v in stops)
for si, a0 in enumerate(visited_stops):
    b0 = visited_stops[(si + 1) % len(visited_stops)]
    span_end = (b0 - a0) % n or n  # edges from this stop to the next stop
    a = 0
    while a < span_end:
        best = 1
        for j in range(2, span_end - a + 1):
            _, _, dmax, amax = span_eval((a0 + a) % n, j)
            if amax >= theta or dmax > dfrac * h:
                break
            best = j
        k, L, dmax, amax = span_eval((a0 + a) % n, best)
        spans.append((loop[(a0 + a) % n], best, L, k, dmax, amax))
        a += best
tot = sum(s[3] for s in spans)
wd = max(spans, key=lambda s: s[4]); wa = max(spans, key=lambda s: s[5])
print(f'ratio={ratio} h={h:.4f} theta={theta} dist<={dfrac}h spans={len(spans)} quads_on_rim={tot} '
      f'worst_chord_dev={wd[4]:.5f} ({wd[4]/h:.3f} h) worst_bend_passed={wa[5]:.2f} deg')
