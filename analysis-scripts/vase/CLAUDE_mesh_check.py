#!/usr/bin/env python3
"""CLAUDE_mesh_check.py MESH.obj   (scratch; independent of every product validator)

Reads only 'v' and 'f' lines. Prints one line starting with CLAUDE_MESH.
Valid means: no non-quad faces, no repeated indices, no non-manifold edge, no orientation conflict,
no folded quad (a triangle of the quad turns against the quad's Newell normal) and no collapsed quad
(an edge or area below a relative tolerance). Closed means no boundary edge.
Angles: interior corner angles of the quads in degrees; fold_candidates counts adjacent quad normals with
cosine below 0 (a turn above 90 degrees across an edge); it is reported, not judged.
"""
import collections
import math
import sys


def load(path):
    verts, faces = [], []
    with open(path) as handle:
        for line in handle:
            parts = line.split()
            if not parts:
                continue
            if parts[0] == 'v':
                verts.append(tuple(float(x) for x in parts[1:4]))
            elif parts[0] == 'f':
                faces.append([int(p.split('/')[0]) - 1 for p in parts[1:]])
    return verts, faces


def sub(a, b):
    return (a[0] - b[0], a[1] - b[1], a[2] - b[2])


def cross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def dot(a, b):
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]


def norm(a):
    return math.sqrt(dot(a, a))


def main(path):
    verts, faces = load(path)
    nonquad = sum(1 for f in faces if len(f) != 4)
    degenerate = sum(1 for f in faces if len(set(f)) != len(f))
    quads = [f for f in faces if len(f) == 4 and len(set(f)) == 4]
    used = set(i for f in quads for i in f)
    edge_faces = collections.defaultdict(list)  # undirected edge -> [(face, direction)]
    for fi, f in enumerate(quads):
        for k in range(4):
            a, b = f[k], f[(k + 1) % 4]
            edge_faces[frozenset((a, b))].append((fi, (a, b)))
    boundary = sum(1 for v in edge_faces.values() if len(v) == 1)
    nonmanifold = sum(1 for v in edge_faces.values() if len(v) > 2)
    orient_conflicts = 0
    for v in edge_faces.values():
        if len(v) == 2 and v[0][1] == v[1][1]:
            orient_conflicts += 1
    parent = list(range(len(quads)))

    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    for v in edge_faces.values():
        if len(v) == 2:
            parent[find(v[0][0])] = find(v[1][0])
    components = len(set(find(i) for i in range(len(quads)))) if quads else 0

    # geometry
    edge_lengths = []
    for f in quads:
        for k in range(4):
            edge_lengths.append(norm(sub(verts[f[(k + 1) % 4]], verts[f[k]])))
    mean_edge = sum(edge_lengths) / len(edge_lengths) if edge_lengths else 0.0
    folded, collapsed = [], []
    angles = []
    unit_normals = []
    for fi, f in enumerate(quads):
        p = [verts[i] for i in f]
        newell = (0.0, 0.0, 0.0)
        for k in range(4):
            newell = tuple(newell[c] + cross(p[k], p[(k + 1) % 4])[c] for c in range(3))
        area = 0.5 * norm(newell)
        n1 = cross(sub(p[1], p[0]), sub(p[2], p[0]))
        n2 = cross(sub(p[2], p[0]), sub(p[3], p[0]))
        if dot(n1, newell) <= 0.0 or dot(n2, newell) <= 0.0:
            folded.append(fi)
        min_edge = min(norm(sub(p[(k + 1) % 4], p[k])) for k in range(4))
        if mean_edge == 0.0 or min_edge <= 1e-9 * mean_edge or area <= 1e-12 * mean_edge * mean_edge:
            collapsed.append(fi)
        for k in range(4):
            a = sub(p[k - 1], p[k])
            b = sub(p[(k + 1) % 4], p[k])
            na, nb = norm(a), norm(b)
            if na > 0.0 and nb > 0.0:
                c = max(-1.0, min(1.0, dot(a, b) / (na * nb)))
                angles.append(math.degrees(math.acos(c)))
        nn = norm(newell)
        unit_normals.append(tuple(x / nn for x in newell) if nn > 0.0 else None)
    fold_candidates = 0
    min_adj_cos = None
    for v in edge_faces.values():
        if len(v) == 2:
            na, nb = unit_normals[v[0][0]], unit_normals[v[1][0]]
            if na is None or nb is None:
                continue
            cosv = dot(na, nb)
            min_adj_cos = cosv if min_adj_cos is None else min(min_adj_cos, cosv)
            if cosv < 0.0:
                fold_candidates += 1
    chi = len(used) - len(edge_faces) + len(quads)
    valid = (nonquad == 0 and degenerate == 0 and nonmanifold == 0 and orient_conflicts == 0
             and not folded and not collapsed and len(quads) > 0)
    amin = min(angles) if angles else float('nan')
    amax = max(angles) if angles else float('nan')
    print(f"CLAUDE_MESH file={path} verts={len(verts)} quads={len(quads)} nonquad={nonquad} "
          f"degenerate={degenerate} edges={len(edge_faces)} boundary={boundary} nonmanifold={nonmanifold} "
          f"closed={1 if boundary == 0 and nonmanifold == 0 and quads else 0} orient_conflicts={orient_conflicts} "
          f"components={components} chi={chi} folded={len(folded)} collapsed={len(collapsed)} "
          f"angle_min={amin:.2f} angle_max={amax:.2f} angles_lt10={sum(1 for a in angles if a < 10.0)} "
          f"angles_gt170={sum(1 for a in angles if a > 170.0)} min_adj_cos={min_adj_cos if min_adj_cos is None else round(min_adj_cos, 4)} "
          f"fold_candidates={fold_candidates} valid={1 if valid else 0}")


if __name__ == '__main__':
    if len(sys.argv) != 2:
        sys.exit('usage: CLAUDE_mesh_check.py MESH.obj')
    main(sys.argv[1])
