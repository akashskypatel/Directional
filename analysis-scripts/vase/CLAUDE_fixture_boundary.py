#!/usr/bin/env python3
"""CLAUDE_fixture_boundary.py MESH TARGET_DUMP (scratch; mesh facts, derived).
Mesh boundary (edges used once): edge count, loops, total length, and rim divisions at the local target
(sum of L / mean target of the two ends). Also the closed/open status."""
import sys
from collections import Counter, defaultdict
import numpy as np
mesh_path, tgt_path = sys.argv[1], sys.argv[2]
if mesh_path.endswith('.off'):
    tok = open(mesh_path).read().split(); nv, nf = int(tok[1]), int(tok[2])
    V = np.array([float(x) for x in tok[4:4 + 3 * nv]]).reshape(nv, 3)
    pos = 4 + 3 * nv; F = []
    for _ in range(nf):
        k = int(tok[pos]); F.append([int(x) for x in tok[pos + 1:pos + 1 + k]]); pos += 1 + k
else:
    Vl, F = [], []
    for line in open(mesh_path):
        p = line.split()
        if not p: continue
        if p[0] == 'v': Vl.append([float(x) for x in p[1:4]])
        elif p[0] == 'f': F.append([int(t.split('/')[0]) - 1 for t in p[1:]])
    V = np.array(Vl)
T = np.loadtxt(tgt_path)[:, 0]
use = Counter()
for f in F:
    for a, b in zip(f, f[1:] + f[:1]): use[(min(a, b), max(a, b))] += 1
bnd = [e for e, c in use.items() if c == 1]
adj = defaultdict(list)
for a, b in bnd: adj[a].append(b); adj[b].append(a)
seen = set(); loops = []
for s0 in sorted(adj):
    if s0 in seen: continue
    comp = []; stack = [s0]; seen.add(s0)
    while stack:
        v = stack.pop(); comp.append(v)
        for w in adj[v]:
            if w not in seen: seen.add(w); stack.append(w)
    loops.append(comp)
L = sum(float(np.linalg.norm(V[a] - V[b])) for a, b in bnd)
div = sum(float(np.linalg.norm(V[a] - V[b])) / (0.5 * (T[a] + T[b])) for a, b in bnd)
print(f'verts={len(V)} faces={len(F)} boundary_edges={len(bnd)} loops={len(loops)} boundary_length={L:.4f} '
      f'rim_divisions_at_local_target={div:.1f} mean_local_target_on_rim={np.mean([T[v] for v in adj]) if adj else float("nan"):.4f}')
