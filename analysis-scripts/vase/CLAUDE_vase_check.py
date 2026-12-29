#!/usr/bin/env python3
"""CLAUDE_vase_check.py QUAD.obj INPUT.off FIELD.rawfield   (scratch; independent of every product validator)

Open-surface checks of a quad mesh against its input surface and its cross field. Reads only the three files.
Folds and collapses are taken from CLAUDE_mesh_check.py (run as a subprocess; its own rules).
Prints CLAUDE_CHECK lines; the last line is CLAUDE_CHECK_VERDICT pass|fail with the failing checks.
Topology: every quad, no repeated index, edge use 1 or 2, boundary edges form one simple loop, chi = V - E + F.
Rim: boundary vertices of the quad mesh lie on the input boundary edges (closest-point distance).
Field: per quad edge, the angle (degrees, lines, 0..45) to the nearest field direction of the input face that holds
its midpoint (closest point). Singularities: holonomy of the field around each interior input vertex (quarter turns);
an interior quad vertex of valence != 4 must lie within one mean input edge of a nonzero-holonomy input vertex.
"""
import math
import os
import subprocess
import sys
import collections
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))


def load_obj_quads(path):
    verts, faces = [], []
    with open(path) as handle:
        for line in handle:
            parts = line.split()
            if not parts:
                continue
            if parts[0] == 'v':
                verts.append([float(x) for x in parts[1:4]])
            elif parts[0] == 'f':
                faces.append([int(p.split('/')[0]) - 1 for p in parts[1:]])
    return np.array(verts, float), faces


def load_input(path):
    if path.endswith('.obj'):
        verts, faces = load_obj_quads(path)
        return verts, np.array(faces, int)
    return load_off(path)


def load_off(path):
    with open(path) as handle:
        tokens = handle.read().split()
    assert tokens[0] == 'OFF', 'not OFF'
    nv, nf = int(tokens[1]), int(tokens[2])
    values = tokens[4:]
    verts = np.array([float(x) for x in values[:3 * nv]]).reshape(nv, 3)
    rest = values[3 * nv:]
    faces, pos = [], 0
    for _ in range(nf):
        k = int(rest[pos])
        faces.append([int(x) for x in rest[pos + 1:pos + 1 + k]])
        pos += 1 + k
    return verts, np.array(faces, int)


def load_rawfield(path):
    with open(path) as handle:
        header = handle.readline().split()
        degree, count = int(header[0]), int(header[1])
        rows = [[float(x) for x in line.split()] for line in handle if line.strip()]
    assert degree == 4 and len(rows) == count, 'unexpected rawfield layout'
    return np.array(rows, float).reshape(count, 4, 3)


def closest_point(p, V, F):
    """Closest point on the input surface to p: returns (distance, face index, point)."""
    A, B, C = V[F[:, 0]], V[F[:, 1]], V[F[:, 2]]
    n = np.cross(B - A, C - A)
    area2 = np.linalg.norm(n, axis=1)
    nh = np.where(area2[:, None] > 0, n / np.maximum(area2[:, None], 1e-300), 0.0)
    proj = p - ((p - A) * nh).sum(1)[:, None] * nh
    # barycentric of the projection
    v0, v1, v2 = B - A, C - A, proj - A
    d00, d01, d11 = (v0 * v0).sum(1), (v0 * v1).sum(1), (v1 * v1).sum(1)
    d20, d21 = (v2 * v0).sum(1), (v2 * v1).sum(1)
    den = d00 * d11 - d01 * d01
    vb = np.where(den != 0, (d11 * d20 - d01 * d21) / np.where(den != 0, den, 1), -1)
    wb = np.where(den != 0, (d00 * d21 - d01 * d20) / np.where(den != 0, den, 1), -1)
    inside = (vb >= -1e-12) & (wb >= -1e-12) & (vb + wb <= 1 + 1e-12) & (area2 > 0)
    best = np.linalg.norm(p - proj, axis=1)
    best_pt = proj.copy()
    for (P, Q) in ((A, B), (B, C), (C, A)):
        PQ = Q - P
        L2 = (PQ * PQ).sum(1)
        t = np.clip(((p - P) * PQ).sum(1) / np.where(L2 > 0, L2, 1), 0, 1)
        q = P + t[:, None] * PQ
        d = np.linalg.norm(p - q, axis=1)
        better = d < best
        best = np.where(better, d, best)
        best_pt = np.where(better[:, None], q, best_pt)
    best = np.where(inside, np.linalg.norm(p - proj, axis=1), best)
    best_pt = np.where(inside[:, None], proj, best_pt)
    # faces with an inside projection keep the plane distance, which is the true distance for them
    i = int(np.argmin(best))
    return float(best[i]), i, best_pt[i]


def face_frames(V, F):
    A, B, C = V[F[:, 0]], V[F[:, 1]], V[F[:, 2]]
    n = np.cross(B - A, C - A)
    return n / np.maximum(np.linalg.norm(n, axis=1)[:, None], 1e-300)


def transport(w, t, mf, mg):
    return (w @ t) * t - (w @ mf) * mg


def inward(V, F, f, i, j):
    """Unit direction from the edge (i, j) into face f."""
    t = V[j] - V[i]
    t = t / np.linalg.norm(t)
    k = [x for x in F[f] if x not in (i, j)][0]
    n = np.cross(V[F[f][1]] - V[F[f][0]], V[F[f][2]] - V[F[f][0]])
    m = np.cross(n, t)
    m = m / np.linalg.norm(m)
    if np.dot(m, V[k] - V[i]) < 0:
        m = -m
    return t, m


def holonomy_singularities(V, F, field):
    """Quarter-turn holonomy around each interior input vertex (0 means regular)."""
    normals = face_frames(V, F)
    edge_faces = collections.defaultdict(list)
    for f, tri in enumerate(F):
        for k in range(3):
            edge_faces[frozenset((tri[k], tri[(k + 1) % 3]))].append(f)
    faces_of = collections.defaultdict(list)
    for f, tri in enumerate(F):
        for x in tri:
            faces_of[x].append(f)
    H = np.zeros(len(V), int)
    interior = np.zeros(len(V), bool)
    for v, fl in faces_of.items():
        # walk the faces around v: face -> neighbour across an edge (v, w)
        boundary_edge = False
        for f in fl:
            for x in F[f]:
                if x == v:
                    continue
                if len(edge_faces[frozenset((v, x))]) != 2:
                    boundary_edge = True
        if boundary_edge:
            continue
        interior[v] = True
        start = fl[0]
        cur = start
        prev_edge_other = None
        u = field[start, 0].copy()
        order = [start]
        visited = {start}
        ok = True
        while True:
            # neighbour across an edge of cur that contains v and is not the previous edge
            nxt = None
            for x in F[cur]:
                if x == v:
                    continue
                if prev_edge_other is not None and x == prev_edge_other:
                    continue
                fs = [g for g in edge_faces[frozenset((v, x))] if g != cur]
                if len(fs) == 1 and fs[0] not in visited:
                    nxt = (fs[0], x)
                    break
            if nxt is None:
                break
            g, shared = nxt
            t, mf = inward(V, F, cur, v, shared)
            _, mg = inward(V, F, g, v, shared)
            up = transport(u, t, mf, mg)
            ang = np.array([np.dot(up, field[g, k]) for k in range(4)])
            k = int(np.argmax(ang))
            u = field[g, k].copy()
            visited.add(g)
            prev_edge_other = v
            order.append(g)
            cur = g
            # continue around v: the next step must leave cur through its other edge at v
            prev_edge_other = shared
        if len(order) < 3:
            ok = False
        # close the loop: transport back into the start face across the last shared edge
        last = order[-1]
        shared_last = None
        for x in F[last]:
            if x == v:
                continue
            if start in edge_faces[frozenset((v, x))]:
                shared_last = x
        if shared_last is None:
            interior[v] = False
            continue
        t, mf = inward(V, F, last, v, shared_last)
        _, mg = inward(V, F, start, v, shared_last)
        up = transport(u, t, mf, mg)
        ang = np.array([np.dot(up, field[start, k]) for k in range(4)])
        H[v] = int(np.argmax(ang)) % 4
    return H, interior


def main(quad_path, input_path, field_path):
    lines = []

    def out(text):
        lines.append(text)
        print(text, flush=True)

    V, Qs = load_obj_quads(quad_path)
    Vin, Fin = load_input(input_path)
    field = load_rawfield(field_path)
    out(f'CLAUDE_CHECK inputs quad={os.path.basename(quad_path)} vertices_in={len(Vin)} faces_in={len(Fin)} field_faces={len(field)}')
    fails = []

    # tangency of the field to its faces
    normals = face_frames(Vin, Fin)
    tangency = max(abs(float(field[f, k] @ normals[f])) for f in range(len(Fin)) for k in range(4))
    out(f'CLAUDE_CHECK field_tangency_max={tangency:.3e}')

    # topology of the quad mesh
    used = sorted({x for q in Qs for x in q})
    nonquad = sum(1 for q in Qs if len(q) != 4)
    repeated = sum(1 for q in Qs if len(set(q)) != len(q))
    edge_count = collections.Counter()
    for q in Qs:
        for k in range(4):
            edge_count[frozenset((q[k], q[(k + 1) % 4]))] += 1
    bad_use = sum(1 for c in edge_count.values() if c > 2)
    boundary = [tuple(sorted(e)) for e, c in edge_count.items() if c == 1]
    adjacency = collections.defaultdict(list)
    for a, b in boundary:
        adjacency[a].append(b)
        adjacency[b].append(a)
    loops = 0
    seen = set()
    loop_len = []
    for start in adjacency:
        if start in seen:
            continue
        loops += 1
        stack, comp = [start], set([start])
        seen.add(start)
        while stack:
            x = stack.pop()
            for y in adjacency[x]:
                if y not in seen:
                    seen.add(y)
                    comp.add(y)
                    stack.append(y)
        loop_len.append(len(comp))
    degree_two = all(len(v) == 2 for v in adjacency.values())
    chi = len(used) - len(edge_count) + len(Qs)
    out(f'CLAUDE_CHECK topology quads={len(Qs)} nonquad={nonquad} repeated={repeated} edge_use_gt2={bad_use} '
        f'boundary_edges={len(boundary)} boundary_loops={loops} loop_sizes={loop_len} boundary_degree_two={int(degree_two)} '
        f'vertices_used={len(used)} edges={len(edge_count)} chi={chi}')
    if nonquad or repeated or bad_use or loops != 1 or not degree_two or chi != 1:
        fails.append('topology')

    # folds and collapses from the independent mesh checker
    res = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'CLAUDE_mesh_check.py'), quad_path],
                         capture_output=True, text=True)
    mesh_line = [l for l in res.stdout.splitlines() if l.startswith('CLAUDE_MESH')]
    out('CLAUDE_CHECK mesh_checker ' + (mesh_line[0] if mesh_line else 'NO_OUTPUT rc=%d' % res.returncode))
    if not mesh_line or ' valid=1' not in mesh_line[0]:
        fails.append('mesh-checker')

    # rim: boundary vertices on the input boundary edges
    in_edges = collections.Counter()
    for tri in Fin:
        for k in range(3):
            in_edges[frozenset((tri[k], tri[(k + 1) % 3]))] += 1
    rim_edges = [tuple(sorted(e)) for e, c in in_edges.items() if c == 1]
    bverts = sorted({x for e in boundary for x in e})
    rim_dist = [min(_seg_dist(V[x], Vin[i], Vin[j]) for i, j in rim_edges) for x in bverts]
    mean_in = float(np.mean([np.linalg.norm(Vin[i] - Vin[j]) for i, j in rim_edges]))
    rim_max = max(rim_dist) if rim_dist else float('nan')
    out(f'CLAUDE_CHECK rim input_boundary_edges={len(rim_edges)} output_boundary_vertices={len(bverts)} '
        f'max_distance_to_rim={rim_max:.3e} mean_input_rim_edge={mean_in:.4f} ratio={rim_max / mean_in:.3e}')

    # distance of every quad vertex to the input surface
    vd = [closest_point(V[x], Vin, Fin)[0] for x in used]
    out(f'CLAUDE_CHECK distance max={max(vd):.3e} p99={np.percentile(vd, 99):.3e} ratio_to_mean_input_edge={max(vd) / mean_in:.3e}')
    if max(vd) / mean_in > 1e-3:
        fails.append('distance')

    # field alignment at edge midpoints
    angles = []
    for e in edge_count:
        a, b = tuple(e)
        mid = 0.5 * (V[a] + V[b])
        d, f, _ = closest_point(mid, Vin, Fin)
        t = V[b] - V[a]
        t = t / np.linalg.norm(t)
        nf = normals[f]
        tt = t - (t @ nf) * nf
        if np.linalg.norm(tt) < 1e-12:
            continue
        tt = tt / np.linalg.norm(tt)
        best = 90.0
        for k in range(4):
            w = field[f, k]
            c = min(1.0, abs(float(tt @ w)))
            best = min(best, math.degrees(math.acos(c)))
        angles.append(best)
    angles = np.array(angles)
    out(f'CLAUDE_CHECK field_angle_deg edges={len(angles)} median={np.median(angles):.2f} p95={np.percentile(angles, 95):.2f} max={angles.max():.2f}')
    if np.percentile(angles, 95) > 30.0:
        fails.append('field-angle')

    # singularities of the input field and irregular quad vertices
    H, interior_in = holonomy_singularities(Vin, Fin, field)
    sing = [v for v in range(len(Vin)) if interior_in[v] and H[v] != 0]
    valence = collections.Counter()
    nbr = collections.defaultdict(set)
    for q in Qs:
        for k in range(4):
            nbr[q[k]].add(q[(k + 1) % 4])
            nbr[q[(k + 1) % 4]].add(q[k])
    bset = set(bverts)
    irregular = [(x, len(nbr[x])) for x in used if x not in bset and len(nbr[x]) != 4]
    matched, unmatched_out = 0, []
    for x, val in irregular:
        near = [s for s in sing if np.linalg.norm(Vin[s] - V[x]) <= mean_in]
        if near:
            matched += 1
        else:
            unmatched_out.append((x, val))
    sing_matched = sum(1 for s in sing if any(np.linalg.norm(Vin[s] - V[x]) <= mean_in for x, _ in irregular))
    out(f'CLAUDE_CHECK singularities input_interior_nonzero_holonomy={len(sing)} holonomies={sorted(collections.Counter(int(H[s]) for s in sing).items())} '
        f'quad_irregular_interior={len(irregular)} valences={sorted(collections.Counter(v for _, v in irregular).items())} '
        f'irregular_near_singularity={matched} singularities_with_irregular={sing_matched} unmatched_irregular={len(unmatched_out)}')
    if unmatched_out or sing_matched != len(sing):
        fails.append('singularities')
    out('CLAUDE_CHECK_VERDICT ' + ('pass' if not fails else 'fail ' + ','.join(fails)))


def _seg_dist(p, P, Q):
    PQ = Q - P
    L2 = float(PQ @ PQ)
    t = 0.0 if L2 == 0 else min(1.0, max(0.0, float((p - P) @ PQ) / L2))
    return float(np.linalg.norm(p - (P + t * PQ)))


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2], sys.argv[3])
