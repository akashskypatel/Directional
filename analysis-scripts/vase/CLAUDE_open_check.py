#!/usr/bin/env python3
"""CLAUDE_open_check.py OUT.obj INPUT.off [TOL] (scratch only; independent of the producer code).
Reads the output OBJ (v, f) and the input OFF. Prints one CLAUDE_OPEN line with:
- quads, non-quad faces, repeated indices, non-manifold edges, orientation conflicts;
- boundary edges, boundary loops (components of the boundary graph), boundary vertices of degree != 2;
- Euler characteristic V - E + F over the output, connected components (face adjacency);
- valence histogram of interior vertices, the interior vertices with valence != 4, and of boundary vertices;
- rim check against the input: input boundary edges (edges used once by input faces), output boundary vertices
  lying on an input boundary edge (distance <= TOL * scale), input rim length and output boundary length;
- folds and collapsed quads and angles: taken from CLAUDE_mesh_check.py (run as a subprocess, its CLAUDE_MESH line)."""
import collections
import math
import os
import subprocess
import sys

out_path, in_path = sys.argv[1], sys.argv[2]
TOL = float(sys.argv[3]) if len(sys.argv) > 3 else 1e-9


def read_obj(path):
    V, F = [], []
    with open(path) as fh:
        for line in fh:
            p = line.split()
            if not p:
                continue
            if p[0] == 'v':
                V.append(tuple(float(x) for x in p[1:4]))
            elif p[0] == 'f':
                F.append([int(t.split('/')[0]) - 1 for t in p[1:]])
    return V, F


def read_off(path):
    with open(path) as fh:
        tokens = fh.read().split()
    assert tokens[0] == 'OFF', 'not OFF'
    nv, nf = int(tokens[1]), int(tokens[2])
    pos = 4
    V = [tuple(float(x) for x in tokens[pos + 3 * i: pos + 3 * i + 3]) for i in range(nv)]
    pos += 3 * nv
    F = []
    for _ in range(nf):
        k = int(tokens[pos]); F.append([int(x) for x in tokens[pos + 1: pos + 1 + k]]); pos += 1 + k
    return V, F


V, F = read_obj(out_path)
IV, IF = read_obj(in_path) if in_path.endswith('.obj') else read_off(in_path)
edge_faces = collections.defaultdict(list)
directed = collections.Counter()
nonquad = sum(1 for f in F if len(f) != 4)
repeated = sum(1 for f in F if len(set(f)) != len(f))
for fi, f in enumerate(F):
    for a, b in zip(f, f[1:] + f[:1]):
        edge_faces[(min(a, b), max(a, b))].append(fi)
        directed[(a, b)] += 1
nonmanifold = sum(1 for v in edge_faces.values() if len(v) > 2)
orient_conflicts = sum(1 for (a, b), c in directed.items() if c > 1)
boundary_edges = [e for e, v in edge_faces.items() if len(v) == 1]
bnd_adj = collections.defaultdict(list)
for a, b in boundary_edges:
    bnd_adj[a].append(b); bnd_adj[b].append(a)
bad_bnd_degree = sum(1 for v in bnd_adj if len(bnd_adj[v]) != 2)
seen = set(); loops = 0
for v in bnd_adj:
    if v in seen: continue
    loops += 1; stack = [v]; seen.add(v)
    while stack:
        x = stack.pop()
        for y in bnd_adj[x]:
            if y not in seen: seen.add(y); stack.append(y)
used = set(i for f in F for i in f)
euler = len(used) - len(edge_faces) + len(F)
# face components
parent = list(range(len(F)))
def find(x):
    while parent[x] != x:
        parent[x] = parent[parent[x]]; x = parent[x]
    return x
for e, fl in edge_faces.items():
    for g in fl[1:]:
        parent[find(g)] = find(fl[0])
components = len({find(i) for i in range(len(F))})
valence = collections.Counter()
for (a, b) in edge_faces:
    valence[a] += 1; valence[b] += 1
bnd_vertices = set(bnd_adj)
interior_irregular = sorted((v, valence[v]) for v in used if v not in bnd_vertices and valence[v] != 4)
boundary_valence = collections.Counter(valence[v] for v in bnd_vertices)
interior_hist = collections.Counter(valence[v] for v in used if v not in bnd_vertices)
# rim against the input: input boundary edges are the edges used once by input faces
in_edges = collections.Counter()
for f in IF:
    for a, b in zip(f, f[1:] + f[:1]):
        in_edges[(min(a, b), max(a, b))] += 1
in_rim = [e for e, c in in_edges.items() if c == 1]
scale = max(max(p[i] for p in IV) - min(p[i] for p in IV) for i in range(3))
def seg_dist(p, a, b):
    ax, ay, az = a; bx, by, bz = b; px, py, pz = p
    d = (bx - ax, by - ay, bz - az); L2 = d[0] ** 2 + d[1] ** 2 + d[2] ** 2
    t = 0.0 if L2 == 0 else max(0.0, min(1.0, ((px - ax) * d[0] + (py - ay) * d[1] + (pz - az) * d[2]) / L2))
    q = (ax + t * d[0], ay + t * d[1], az + t * d[2])
    return math.dist(p, q)
off_rim = 0; worst = 0.0
for v in bnd_vertices:
    dmin = min(seg_dist(V[v], IV[a], IV[b]) for a, b in in_rim)
    worst = max(worst, dmin)
    if dmin > TOL * scale: off_rim += 1
in_rim_len = sum(math.dist(IV[a], IV[b]) for a, b in in_rim)
out_bnd_len = sum(math.dist(V[a], V[b]) for a, b in boundary_edges)
rim_vertices_in = set(i for e in in_rim for i in e)
rim_cover = sum(1 for v in rim_vertices_in if any(v == a or v == b for a, b in boundary_edges))
print(f"CLAUDE_OPEN file={out_path.split('/')[-1]} verts_used={len(used)} quads={len(F)} nonquad={nonquad} "
      f"repeated={repeated} nonmanifold={nonmanifold} orient_conflicts={orient_conflicts} "
      f"boundary_edges={len(boundary_edges)} boundary_loops={loops} boundary_bad_degree={bad_bnd_degree} "
      f"euler={euler} components={components}")
print(f"CLAUDE_OPEN_VALENCE interior_hist={dict(sorted(interior_hist.items()))} boundary_hist={dict(sorted(boundary_valence.items()))} "
      f"interior_irregular={interior_irregular}")
print(f"CLAUDE_OPEN_RIM input_rim_edges={len(in_rim)} input_rim_length={in_rim_len:.9g} output_boundary_length={out_bnd_len:.9g} "
      f"boundary_vertices_off_rim={off_rim} worst_off_rim={worst:.3g} rim_vertices_uncovered={len(rim_vertices_in) - rim_cover} scale={scale:.6g}")
here = os.path.dirname(os.path.abspath(__file__))
res = subprocess.run([sys.executable, '-I', os.path.join(here, 'CLAUDE_mesh_check.py'), out_path],
                     capture_output=True, text=True)
for line in res.stdout.splitlines():
    if line.startswith('CLAUDE_MESH'):
        print(line)
