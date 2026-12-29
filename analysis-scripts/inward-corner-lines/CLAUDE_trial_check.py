#!/usr/bin/env python3
"""Independent quad-mesh check for the region-route trial (scratch only; not product code).

Usage:
  CLAUDE_trial_check.py check --source S.obj --quads Q.obj [--hard-edges H.txt] [--field F.rawfield] [--chi N]
  CLAUDE_trial_check.py selftest

Hard-edge file: one "a b" pair per line, 0-based source vertex indices (CLAUDE_TRIAL_HARD_EDGE lines
from the trial build, minus the prefix). Field file: CLAUDE_AUTOFIELD rawfield format written by
cli::write_field: first line "degree count", then one line per source triangle with degree*3 numbers.

Gating checks (verdict PASS needs all): closed, quad_only, no_degenerate, manifold, orientation_consistent,
chi_matches (when --chi given), no_folded (min scaled Jacobian > 0), no_folded_neighbour, hard_edges_exact.
Metrics (reported, not gated): irregular vertices, corner angles, edge lengths, scaled Jacobian, distance
to source, field alignment (when --field given; nearest source triangle by centroid, an approximation).
"""
import argparse
import collections
import functools
import math
import os
import sys
import tempfile


def read_obj(path):
    verts, faces = [], []
    with open(path) as handle:
        for line in handle:
            parts = line.split()
            if not parts:
                continue
            if parts[0] == 'v':
                verts.append(tuple(float(x) for x in parts[1:4]))
            elif parts[0] == 'f':
                faces.append(tuple(int(tok.split('/')[0]) - 1 for tok in parts[1:]))
    return verts, faces


def sub(a, b):
    return (a[0] - b[0], a[1] - b[1], a[2] - b[2])


def add(a, b):
    return (a[0] + b[0], a[1] + b[1], a[2] + b[2])


def scale(a, s):
    return (a[0] * s, a[1] * s, a[2] * s)


def dot(a, b):
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]


def cross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def norm(a):
    return math.sqrt(dot(a, a))


def unit(a):
    n = norm(a)
    return scale(a, 1.0 / n) if n > 0.0 else (0.0, 0.0, 0.0)


def newell_normal(points):
    n = (0.0, 0.0, 0.0)
    for i in range(len(points)):
        p, q = points[i], points[(i + 1) % len(points)]
        n = add(n, cross(p, q))
    return n


def point_triangle_distance(p, a, b, c):
    """Closest-point distance from p to triangle abc (Ericson, Real-Time Collision Detection 5.1.5)."""
    ab, ac, ap = sub(b, a), sub(c, a), sub(p, a)
    d1, d2 = dot(ab, ap), dot(ac, ap)
    if d1 <= 0 and d2 <= 0:
        q = a
    else:
        bp = sub(p, b)
        d3, d4 = dot(ab, bp), dot(ac, bp)
        cp = sub(p, c)
        d5, d6 = dot(ab, cp), dot(ac, cp)
        vc, vb, va = d1 * d4 - d3 * d2, d5 * d2 - d1 * d6, d3 * d6 - d5 * d4
        if d3 >= 0 and d4 <= d3:
            q = b
        elif d6 >= 0 and d5 <= d6:
            q = c
        elif vc <= 0 and d1 >= 0 and d3 <= 0:
            q = add(a, scale(ab, d1 / (d1 - d3)))
        elif vb <= 0 and d2 >= 0 and d6 <= 0:
            q = add(a, scale(ac, d2 / (d2 - d6)))
        elif va <= 0 and (d4 - d3) >= 0 and (d5 - d6) >= 0:
            w = (d4 - d3) / ((d4 - d3) + (d5 - d6))
            q = add(b, scale(sub(c, b), w))
        else:
            denom = 1.0 / (va + vb + vc)
            v, w = vb * denom, vc * denom
            q = add(a, add(scale(ab, v), scale(ac, w)))
    return norm(sub(p, q))


def segment_param(p, a, b):
    """Return (t, distance) of p projected on segment ab, t unclamped."""
    ab = sub(b, a)
    length2 = dot(ab, ab)
    t = dot(sub(p, a), ab) / length2
    closest = add(a, scale(ab, t))
    return t, norm(sub(p, closest))


def check_hard_edges(verts, faces, src_verts, hard_pairs, tol):
    """Every hard edge must have quad vertices at both ends and its segment must be covered by quad
    edges lying on it, contiguously and without overlap. Returns (ok, detail)."""
    def find_vertex(p):
        for i, v in enumerate(verts):
            if norm(sub(v, p)) <= tol:
                return i
        return None

    edges = set()
    for f in faces:
        for k in range(len(f)):
            a, b = f[k], f[(k + 1) % len(f)]
            edges.add((min(a, b), max(a, b)))
    # Required source points: sharp-line ends, junctions and bends (not straight interior vertices).
    # Each must be an output vertex; straight stretches only need covering by output edges.
    incident = collections.defaultdict(list)
    for a_src, b_src in hard_pairs:
        incident[a_src].append(b_src)
        incident[b_src].append(a_src)
    required = set()
    for v, nbrs in incident.items():
        if len(nbrs) != 2:
            required.add(v)
            continue
        u = sub(src_verts[nbrs[0]], src_verts[v])
        w = sub(src_verts[nbrs[1]], src_verts[v])
        cross = (u[1] * w[2] - u[2] * w[1], u[2] * w[0] - u[0] * w[2], u[0] * w[1] - u[1] * w[0])
        if norm(cross) > 1e-9 * norm(u) * norm(w):
            required.add(v)
    for v in sorted(required):
        if find_vertex(src_verts[v]) is None:
            return False, 'corner or bend source vertex %d is not an output vertex' % v
    for a_src, b_src in hard_pairs:
        pa, pb = src_verts[a_src], src_verts[b_src]
        intervals = []
        for (u, v) in edges:
            tu, du = segment_param(verts[u], pa, pb)
            tv, dv = segment_param(verts[v], pa, pb)
            if du <= tol and dv <= tol:
                lo, hi = sorted((tu, tv))
                lo, hi = max(lo, 0.0), min(hi, 1.0)
                if hi > lo:
                    intervals.append((lo, hi))
        intervals.sort()
        cursor = 0.0
        for lo, hi in intervals:
            if abs(lo - cursor) > 1e-7:
                return False, 'hard edge %d-%d: gap or overlap at t=%.9f' % (a_src, b_src, cursor)
            cursor = hi
        if abs(cursor - 1.0) > 1e-7 or not intervals:
            return False, 'hard edge %d-%d: not covered to its end (reached t=%.9f)' % (a_src, b_src, cursor)
    return True, 'covered %d hard edges exactly' % len(hard_pairs)


def check(source_path, quads_path, hard_path=None, field_path=None, chi=None):
    src_verts, src_faces = read_obj(source_path)
    verts, faces = read_obj(quads_path)
    rep = {}
    gates = {}

    diag = norm(sub(
        (min(v[0] for v in verts), min(v[1] for v in verts), min(v[2] for v in verts)),
        (max(v[0] for v in verts), max(v[1] for v in verts), max(v[2] for v in verts))))
    tol = 1e-9 * max(diag, 1e-30)

    nonquad = [i for i, f in enumerate(faces) if len(f) != 4]
    degenerate = [i for i, f in enumerate(faces) if len(set(f)) != len(f)]
    gates['quad_only'] = not nonquad
    gates['no_degenerate'] = not degenerate
    rep['nonquad_faces'] = len(nonquad)
    rep['degenerate_faces'] = len(degenerate)

    edge_faces = {}
    for fi, f in enumerate(faces):
        for k in range(len(f)):
            a, b = f[k], f[(k + 1) % len(f)]
            edge_faces.setdefault((min(a, b), max(a, b)), []).append((fi, (a, b)))
    boundary = sum(1 for l in edge_faces.values() if len(l) == 1)
    nonmanifold = sum(1 for l in edge_faces.values() if len(l) > 2)
    conflicts = sum(1 for l in edge_faces.values() if len(l) == 2 and l[0][1] == l[1][1])
    gates['closed'] = boundary == 0
    gates['manifold'] = nonmanifold == 0
    gates['orientation_consistent'] = conflicts == 0 and nonmanifold == 0
    rep['boundary_edges'] = boundary
    rep['nonmanifold_edges'] = nonmanifold
    rep['orientation_conflicts'] = conflicts

    used = set(v for f in faces for v in f)
    chi_value = len(used) - len(edge_faces) + len(faces)
    rep['chi'] = chi_value
    rep['unused_vertices'] = len(verts) - len(used)
    gates['chi_matches'] = True if chi is None else chi_value == chi

    parent = {v: v for v in used}
    def find(v):
        while parent[v] != v:
            parent[v] = parent[parent[v]]
            v = parent[v]
        return v
    for f in faces:
        for v in f[1:]:
            parent[find(v)] = find(f[0])
    components = len({find(v) for v in used})
    rep['components'] = components
    gates['one_component'] = components == 1

    valence = {v: 0 for v in used}
    for (a, b) in edge_faces:
        valence[a] += 1
        valence[b] += 1
    rep['irregular_vertices'] = sum(1 for v in used if valence[v] != 4)
    rep['valence_hist'] = dict(sorted(collections.Counter(valence.values()).items()))

    normals = []
    jac_min, corner_min, corner_max = [], 180.0, 0.0
    edge_len_min, edge_len_max = float('inf'), 0.0
    quad_ratio_max = 0.0
    ltw_values = []
    for f in faces:
        pts = [verts[v] for v in f]
        n = newell_normal(pts)
        normals.append(n)
        n_hat = unit(n)
        jac = []
        m = len(f)
        for k in range(m):
            cur, nxt, prv = pts[k], pts[(k + 1) % m], pts[(k - 1) % m]
            a, b = unit(sub(nxt, cur)), unit(sub(prv, cur))
            jac.append(dot(cross(a, b), n_hat))
            ang = math.degrees(math.acos(max(-1.0, min(1.0, dot(a, b)))))
            corner_min = min(corner_min, ang)
            corner_max = max(corner_max, ang)
        jac_min.append(min(jac))
        lens = [norm(sub(pts[k], pts[(k + 1) % m])) for k in range(m)]
        edge_len_min = min(edge_len_min, min(lens))
        edge_len_max = max(edge_len_max, max(lens))
        quad_ratio_max = max(quad_ratio_max, max(lens) / max(min(lens), 1e-300))
        if m == 4:
            # Length-to-width: the mean of each opposite pair of sides, larger over smaller, at least 1.
            length = 0.5 * (lens[0] + lens[2])
            width = 0.5 * (lens[1] + lens[3])
            ltw_values.append(max(length, width) / max(min(length, width), 1e-300))
    rep['length_to_width_max'] = max(ltw_values) if ltw_values else float('nan')
    rep['length_to_width_mean'] = sum(ltw_values) / len(ltw_values) if ltw_values else float('nan')
    rep['scaled_jacobian_min'] = min(jac_min) if jac_min else float('nan')
    rep['corner_angle_min_deg'] = corner_min
    rep['corner_angle_max_deg'] = corner_max
    rep['edge_length_min'] = edge_len_min
    rep['edge_length_max'] = edge_len_max
    rep['edge_length_max_over_min_quad_max'] = quad_ratio_max
    gates['no_folded'] = bool(jac_min) and min(jac_min) > 0.0 and edge_len_min > tol

    folded_pairs = 0
    for (a, b), l in edge_faces.items():
        if len(l) == 2:
            if dot(normals[l[0][0]], normals[l[1][0]]) < -1e-9 * max(norm(normals[l[0][0]]) * norm(normals[l[1][0]]), 1e-300):
                folded_pairs += 1
    rep['folded_neighbour_pairs'] = folded_pairs
    gates['no_folded_neighbour'] = folded_pairs == 0

    dists = []
    for v in used:
        best = min(point_triangle_distance(verts[v], src_verts[f[0]], src_verts[f[1]], src_verts[f[2]])
                   for f in src_faces)
        dists.append(best)
    rep['distance_to_source_max'] = max(dists) if dists else float('nan')
    rep['distance_to_source_mean'] = sum(dists) / len(dists) if dists else float('nan')
    rep['distance_to_source_max_rel_diag'] = rep['distance_to_source_max'] / diag if diag > 0 else float('nan')

    if hard_path is not None:
        pairs = []
        with open(hard_path) as handle:
            for line in handle:
                parts = line.split()
                if len(parts) == 2:
                    pairs.append((int(parts[0]), int(parts[1])))
        ok, detail = check_hard_edges(verts, faces, src_verts, sorted(set(pairs)), tol)
        gates['hard_edges_exact'] = ok
        rep['hard_edge_detail'] = detail
    else:
        rep['hard_edge_detail'] = 'no hard-edge file given (not checked)'
        gates['hard_edges_exact'] = None

    if field_path is not None:
        with open(field_path) as handle:
            degree, count = (int(x) for x in handle.readline().split())
            rows = []
            for _ in range(count):
                vals = [float(x) for x in handle.readline().split()]
                rows.append([unit(tuple(vals[3 * k:3 * k + 3])) for k in range(degree)])
        worst_per_quad, edge_angles = [], []
        for f in faces:
            c = scale(functools.reduce(add, (verts[v] for v in f)), 1.0 / len(f))
            # The source face is the one whose closest point to the quad centre is nearest (a
            # centroid rule picks the wrong face on some quads, and reports angles the field does not have).
            nearest = min(range(len(src_faces)), key=lambda i: point_triangle_distance(
                c, src_verts[src_faces[i][0]], src_verts[src_faces[i][1]], src_verts[src_faces[i][2]]))
            dirs = rows[nearest] if nearest < len(rows) else []
            worst = 0.0
            for k in range(len(f)):
                e = unit(sub(verts[f[(k + 1) % len(f)]], verts[f[k]]))
                best = min((math.degrees(math.acos(max(-1.0, min(1.0, abs(dot(e, d)))))) for d in dirs),
                           default=90.0)
                edge_angles.append(best)
                worst = max(worst, best)
            worst_per_quad.append(worst)
        rep['field_angle_quad_max_deg'] = max(worst_per_quad) if worst_per_quad else float('nan')
        rep['field_angle_quad_mean_deg'] = sum(worst_per_quad) / len(worst_per_quad) if worst_per_quad else float('nan')
        rep['field_angle_edge_mean_deg'] = sum(edge_angles) / len(edge_angles) if edge_angles else float('nan')
        rep['field_note'] = 'source face of nearest closest point to the quad centre (approximation)'

    verdict = all(v is None or v for v in gates.values())
    return verdict, gates, rep


def emit(verdict, gates, rep):
    for key, value in gates.items():
        print('GATE %s %s' % (key, 'NOT_CHECKED' if value is None else ('PASS' if value else 'FAIL')))
    for key, value in rep.items():
        if isinstance(value, float):
            print('METRIC %s %.9g' % (key, value))
        else:
            print('METRIC %s %s' % (key, value))
    print('VERDICT %s' % ('PASS' if verdict else 'FAIL'))


# ---------------------------------------------------------------- self-test on known inputs
CUBE_V = [(0, 0, 0), (1, 0, 0), (1, 1, 0), (0, 1, 0), (0, 0, 1), (1, 0, 1), (1, 1, 1), (0, 1, 1)]
CUBE_Q = [(0, 3, 2, 1), (4, 5, 6, 7), (0, 1, 5, 4), (1, 2, 6, 5), (2, 3, 7, 6), (3, 0, 4, 7)]
CUBE_TRI = [(0, 2, 1), (0, 3, 2), (4, 5, 6), (4, 6, 7), (0, 1, 5), (0, 5, 4),
            (1, 2, 6), (1, 6, 5), (2, 3, 7), (2, 7, 6), (3, 0, 4), (3, 4, 7)]
CUBE_EDGES = [(0, 1), (1, 2), (2, 3), (3, 0), (4, 5), (5, 6), (6, 7), (7, 4), (0, 4), (1, 5), (2, 6), (3, 7)]


def torus_grid(n=3):
    """n x n quad torus (major radius 3, minor 1; chi 0) and its triangulation as the source."""
    verts, faces = [], []
    for i in range(n):
        for j in range(n):
            u, w = 2 * math.pi * i / n, 2 * math.pi * j / n
            verts.append(((3 + math.cos(w)) * math.cos(u), (3 + math.cos(w)) * math.sin(u), math.sin(w)))
    for i in range(n):
        for j in range(n):
            a = i * n + j
            b = ((i + 1) % n) * n + j
            c = ((i + 1) % n) * n + (j + 1) % n
            d = i * n + (j + 1) % n
            faces.append((a, b, c, d))
    tris = []
    for f in faces:
        tris.append((f[0], f[1], f[2]))
        tris.append((f[0], f[2], f[3]))
    return verts, faces, tris


def write_obj(path, verts, faces):
    with open(path, 'w') as handle:
        for v in verts:
            handle.write('v %.17g %.17g %.17g\n' % v)
        for f in faces:
            handle.write('f %s\n' % ' '.join(str(i + 1) for i in f))


def selftest():
    """Each broken input must make the named gate FAIL, and the valid inputs must pass the gates
    they are expected to pass. Field cases check the reported field angle against a known value.
    A mismatch is reported as WRONG and makes the self-test fail."""
    work = tempfile.mkdtemp(prefix='CLAUDE_trial_check_')
    cube_src = os.path.join(work, 'cube_src.obj')
    write_obj(cube_src, CUBE_V, CUBE_TRI)
    grid_v, grid_q, grid_t = torus_grid(3)
    torus_src = os.path.join(work, 'torus_src.obj')
    write_obj(torus_src, grid_v, grid_t)
    rows = []

    def case(label, expected, quad_verts, quad_faces, hard=None, chi=None, source=cube_src):
        qpath = os.path.join(work, label + '.obj')
        write_obj(qpath, quad_verts, quad_faces)
        hpath = None
        if hard is not None:
            hpath = os.path.join(work, label + '.hard')
            with open(hpath, 'w') as handle:
                handle.write(''.join('%d %d\n' % pair for pair in hard))
        _, gates, rep = check(source, qpath, hpath, None, chi)
        bad = [g for g, want in expected.items() if gates.get(g) != want]
        ok = not bad
        rows.append((label, ok))
        detail = 'as stated' if ok else 'mismatch on ' + ', '.join(
            '%s (got %s, want %s)' % (g, gates.get(g), expected[g]) for g in bad)
        print('SELFTEST %-30s %s: %s' % (label, 'ok' if ok else 'WRONG', detail))
        return rep

    valid = {'closed': True, 'quad_only': True, 'no_degenerate': True, 'manifold': True,
             'orientation_consistent': True, 'chi_matches': True, 'no_folded': True,
             'no_folded_neighbour': True, 'hard_edges_exact': True, 'one_component': True}
    case('cube_valid', valid, CUBE_V, CUBE_Q, hard=CUBE_EDGES, chi=2)
    moved_1e6 = [(1e-6, 0.0, 0.0)] + CUBE_V[1:]
    case('cube_corner_moved_1e-6', {'hard_edges_exact': False}, moved_1e6, CUBE_Q, hard=CUBE_EDGES, chi=2)
    moved_1e12 = [(1e-12, 0.0, 0.0)] + CUBE_V[1:]
    case('cube_corner_moved_1e-12', {'hard_edges_exact': True}, moved_1e12, CUBE_Q, hard=CUBE_EDGES, chi=2)
    case('two_disjoint_squares', {'one_component': False},
         [(0, 0, 0), (1, 0, 0), (1, 1, 0), (0, 1, 0), (5, 0, 0), (6, 0, 0), (6, 1, 0), (5, 1, 0)],
         [(0, 1, 2, 3), (4, 5, 6, 7)])
    case('cube_triangle_face', {'quad_only': False}, CUBE_V, CUBE_Q[:5] + [(0, 1, 2)], hard=CUBE_EDGES)
    case('cube_repeated_index', {'no_degenerate': False}, CUBE_V, CUBE_Q[:5] + [(0, 0, 1, 5)])
    case('cube_open_one_face', {'closed': False}, CUBE_V, CUBE_Q[1:], hard=CUBE_EDGES)
    case('cube_flipped_face', {'orientation_consistent': False}, CUBE_V,
         [CUBE_Q[0][::-1]] + CUBE_Q[1:], hard=CUBE_EDGES, chi=2)
    case('cube_duplicate_face', {'manifold': False}, CUBE_V, CUBE_Q + [CUBE_Q[0]], hard=CUBE_EDGES)
    case('cube_chi_wrong', {'chi_matches': False, 'closed': True}, CUBE_V, CUBE_Q, hard=CUBE_EDGES, chi=0)
    case('cube_bowtie_face', {'no_folded': False}, CUBE_V, [(0, 2, 3, 1)] + CUBE_Q[1:], hard=None, chi=2)
    # Two coplanar quads whose normals point opposite ways, sharing edge 1-2. Each quad is convex in its
    # own normal (no_folded holds); only the neighbour pair folds.
    fold_v = [(0, 0, 0), (1, 0, 0), (1, 1, 0), (0, 1, 0), (2, 1, 0), (2, 0, 0)]
    case('neighbour_fold_pair', {'no_folded_neighbour': False, 'no_folded': True, 'closed': False},
         fold_v, [(0, 1, 2, 3), (2, 4, 5, 1)], hard=None)
    case('hard_diagonal_uncovered', {'hard_edges_exact': False}, CUBE_V, CUBE_Q, hard=[(0, 2)], chi=2)
    case('hard_endpoint_not_vertex', {'hard_edges_exact': False}, CUBE_V, CUBE_Q, hard=[(0, 1), (0, 2)], chi=2)
    case('torus3x3_chi0_quads', {'closed': True, 'quad_only': True, 'orientation_consistent': True,
                                 'chi_matches': True, 'hard_edges_exact': True},
         grid_v, grid_q, hard=[(0, 1)], chi=0, source=torus_src)

    # Field alignment on a flat 2x2 quad grid over the unit square. Source: two triangles of the square,
    # field directions x and y everywhere (degree 2). Aligned mesh: expect 0 degrees. The same mesh
    # rotated by 20 degrees about the square centre: expect 20 degrees (edge to nearest field line).
    sq_src = os.path.join(work, 'square_src.obj')
    write_obj(sq_src, [(0, 0, 0), (1, 0, 0), (1, 1, 0), (0, 1, 0)], [(0, 1, 2), (0, 2, 3)])
    field_path = os.path.join(work, 'square.rawfield')
    with open(field_path, 'w') as handle:
        handle.write('2 2\n1 0 0 0 1 0\n1 0 0 0 1 0\n')
    grid_pts = [(i / 2.0, j / 2.0, 0.0) for j in range(3) for i in range(3)]
    grid_faces = [(0, 1, 4, 3), (1, 2, 5, 4), (3, 4, 7, 6), (4, 5, 8, 7)]

    def rotated(points, deg):
        c, s = math.cos(math.radians(deg)), math.sin(math.radians(deg))
        out = []
        for x, y, z in points:
            dx, dy = x - 0.5, y - 0.5
            out.append((0.5 + c * dx - s * dy, 0.5 + s * dx + c * dy, z))
        return out

    def field_case(label, points, want_max):
        qpath = os.path.join(work, label + '.obj')
        write_obj(qpath, points, grid_faces)
        _, gates, rep = check(sq_src, qpath, None, field_path, None)
        got = rep.get('field_angle_quad_max_deg')
        ok = got is not None and abs(got - want_max) < 1e-6
        rows.append((label, ok))
        print('SELFTEST %-30s %s: field_angle_quad_max_deg %.6f want %.6f' % (
            label, 'ok' if ok else 'WRONG', got if got is not None else float('nan'), want_max))

    field_case('field_aligned_0deg', grid_pts, 0.0)
    field_case('field_rotated_20deg', rotated(grid_pts, 20.0), 20.0)

    # Two source faces: a large face A in z=0 (field x and y) that contains the quad, and a small face B
    # far above at z=5 (field rotated 20 degrees) whose centroid is nearer the quad centre. The quad must
    # be measured against A (0 degrees); a centroid rule would measure it against B (20 degrees).
    two_src = os.path.join(work, 'two_faces_src.obj')
    write_obj(two_src, [(0, 0, 0), (100, 0, 0), (0, 100, 0), (30, 30, 5), (31, 30, 5), (30, 31, 5)],
              [(0, 1, 2), (3, 4, 5)])
    two_field = os.path.join(work, 'two_faces.rawfield')
    c20, s20 = math.cos(math.radians(20.0)), math.sin(math.radians(20.0))
    with open(two_field, 'w') as handle:
        handle.write('2 2\n1 0 0 0 1 0\n%.12f %.12f 0 %.12f %.12f 0\n' % (c20, s20, -s20, c20))
    quad_pts = [(19, 19, 0), (21, 19, 0), (21, 21, 0), (19, 21, 0)]
    two_q = os.path.join(work, 'two_faces_quad.obj')
    write_obj(two_q, quad_pts, [(0, 1, 2, 3)])
    _, _, rep2 = check(two_src, two_q, None, two_field, None)
    got2 = rep2.get('field_angle_quad_max_deg')
    ok2 = got2 is not None and abs(got2 - 0.0) < 1e-6
    rows.append(('two_faces_nearest_closest_point', ok2))
    print('SELFTEST %-30s %s: field_angle_quad_max_deg %.6f want 0.000000' % (
        'two_faces_nearest_closest_point', 'ok' if ok2 else 'WRONG', got2 if got2 is not None else float('nan')))

    all_ok = all(ok for _, ok in rows)
    print('SELFTEST %s (%d cases)' % ('PASS' if all_ok else 'FAIL', len(rows)))
    return 0 if all_ok else 1


def main(argv):
    if argv and argv[0] == 'selftest':
        return selftest()
    parser = argparse.ArgumentParser()
    sub_parsers = parser.add_subparsers(dest='cmd')
    sub_parsers.add_parser('selftest')
    chk = sub_parsers.add_parser('check')
    chk.add_argument('--source', required=True)
    chk.add_argument('--quads', required=True)
    chk.add_argument('--hard-edges')
    chk.add_argument('--field')
    chk.add_argument('--chi', type=int)
    args = parser.parse_args(argv)
    if args.cmd != 'check':
        parser.print_help()
        return 2
    verdict, gates, rep = check(args.source, args.quads, args.hard_edges, args.field, args.chi)
    emit(verdict, gates, rep)
    return 0 if verdict else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
