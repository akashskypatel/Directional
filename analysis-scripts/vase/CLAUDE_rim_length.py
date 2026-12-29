#!/usr/bin/env python3
# CLAUDE_rim_length.py MESH.off RATIO (scratch, derived numbers only): total boundary length L, wanted edge w = RATIO * bbox diagonal,
# L / w, mean boundary edge length, and the ratio for the exact rim's 148 arcs (142 edges + 6 trace ends, from the round 18 ledger).
import sys, math
from collections import Counter
path, ratio = sys.argv[1], float(sys.argv[2])
with open(path) as f:
    tokens = f.read().split()
assert tokens[0] == "OFF", "not an OFF file"
nv, nf, _ = int(tokens[1]), int(tokens[2]), int(tokens[3])
pos = 4
V = []
for _ in range(nv):
    V.append(tuple(float(t) for t in tokens[pos:pos + 3])); pos += 3
F = []
for _ in range(nf):
    k = int(tokens[pos]); idx = [int(t) for t in tokens[pos + 1:pos + 1 + k]]; pos += 1 + k
    F.append(idx)
edge_count = Counter()
for f_ in F:
    for i in range(len(f_)):
        a, b = f_[i], f_[(i + 1) % len(f_)]
        edge_count[(min(a, b), max(a, b))] += 1
bnd = [e for e, c in edge_count.items() if c == 1]
L = sum(math.dist(V[a], V[b]) for a, b in bnd)
mins = [min(v[i] for v in V) for i in range(3)]; maxs = [max(v[i] for v in V) for i in range(3)]
diag = math.dist(mins, maxs); w = ratio * diag
print("boundary_edges=%d L=%.6f diag=%.6f w=%.6f L/w=%.2f mean_edge=%.6f (L/w for 148 arcs: mean arc=%.6f = %.3f w)" % (
    len(bnd), L, diag, w, L / w, L / len(bnd), L / 148.0, (L / 148.0) / w))
