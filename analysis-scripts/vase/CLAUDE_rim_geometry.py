#!/usr/bin/env python3
"""CLAUDE_rim_geometry.py MESH.off RATIO (scratch, derived numbers only).
Boundary edges (used once), boundary loops, bend angles along each loop (3D turning angle between consecutive
edge vectors), exactly collinear consecutive pairs, total area and area/h^2, with h = RATIO * bbox diagonal."""
import sys
from collections import Counter, defaultdict
import numpy as np

tok = open(sys.argv[1]).read().split()
ratio = float(sys.argv[2])
assert tok[0] == 'OFF'
nv, nf = int(tok[1]), int(tok[2])
V = np.array([float(x) for x in tok[4:4 + 3 * nv]]).reshape(nv, 3)
pos = 4 + 3 * nv
F = []
for _ in range(nf):
    k = int(tok[pos]); F.append([int(x) for x in tok[pos + 1:pos + 1 + k]]); pos += 1 + k
diag = float(np.linalg.norm(V.max(axis=0) - V.min(axis=0)))
h = ratio * diag
use = Counter()
for f in F:
    for a, b in zip(f, f[1:] + f[:1]):
        use[(min(a, b), max(a, b))] += 1
bnd = [e for e, c in use.items() if c == 1]
nonman = [e for e, c in use.items() if c > 2]
adj = defaultdict(list)
for a, b in bnd:
    adj[a].append(b); adj[b].append(a)
seen = set(); loops = []
for start in sorted(adj):
    if start in seen: continue
    loop = [start]; seen.add(start); prev = None; cur = start
    while True:
        nxt = [v for v in adj[cur] if v != prev and v not in seen]
        if not nxt:
            break
        prev, cur = cur, nxt[0]; seen.add(cur); loop.append(cur)
    loops.append(loop)
area = 0.5 * sum(np.linalg.norm(np.cross(V[f[1]] - V[f[0]], V[f[2]] - V[f[0]])) for f in F if len(f) == 3)
print(f'mesh V={nv} F={nf} diag={diag:.4f} ratio={ratio} h={h:.4f} boundary_edges={len(bnd)} nonmanifold_edges={len(nonman)}')
print(f'boundary_loops={len(loops)} loop_sizes={sorted(len(l) for l in loops)[:10]}')
area_over_h2 = area / h ** 2
print(f'area={area:.4f} area/h^2={area_over_h2:.1f}')
for loop in loops:
    if len(loop) < 3: continue
    P = V[loop]; n = len(loop)
    e = np.roll(P, -1, axis=0) - P
    L = np.linalg.norm(e, axis=1)
    turn = []
    collinear = 0
    for i in range(n):
        a = e[i - 1]; b = e[i]
        cr = np.linalg.norm(np.cross(a, b)); dt = np.dot(a, b)
        ang = np.degrees(np.arctan2(cr, dt))
        turn.append(ang)
        if cr <= 1e-10 * np.linalg.norm(a) * np.linalg.norm(b):
            collinear += 1
    turn = np.array(turn)
    print(f'loop n={n} length={L.sum():.4f} mean_edge={L.mean():.4f} edge_len_range=[{L.min():.4f},{L.max():.4f}] '
          f'length/h={L.sum() / h:.2f} exact_collinear_vertices={collinear}')
    print('  bend deg: mean=%.2f max=%.2f ; count<1: %d, <5: %d, <10: %d, <20: %d, >=20: %d' % (
        turn.mean(), turn.max(), (turn < 1).sum(), (turn < 5).sum(), (turn < 10).sum(), (turn < 20).sum(), (turn >= 20).sum()))
    print('  first 12 loop vertex ids:', loop[:12])
