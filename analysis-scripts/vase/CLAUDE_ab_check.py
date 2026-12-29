#!/usr/bin/env python3
# CLAUDE_ab_check.py OUTDIR SOURCE RATIO [FIELD] (scratch, round 17 A/B; independent of the product validators).
# Round 17 revision: adds source and output rim divisions, realized-edge and mean-distance shares.
# Reads only OUTDIR/out.quad.obj (if present), the source mesh (.off or .obj), the optional rawfield, and runs the scratch
# mesh checker tools/CLAUDE_mesh_check.py for folds and collapses. Writes OUTDIR/check.json and prints one CLAUDE_AB line.
# Wanted quad edge = RATIO x bounding-box diagonal of the source (base target; the curvature target can be smaller locally).
import json
import math
import os
import subprocess
import sys
import numpy as np
from scipy.spatial import cKDTree

ROOT = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region"


def read_mesh(path):
    if path.endswith(".off"):
        with open(path) as fh:
            tokens = fh.read().split()
        assert tokens[0] == "OFF"
        nv, nf = int(tokens[1]), int(tokens[2])
        pos = 4
        V = np.array(tokens[pos:pos + 3 * nv], dtype=float).reshape(nv, 3)
        pos += 3 * nv
        F = []
        for _ in range(nf):
            k = int(tokens[pos])
            F.append([int(t) for t in tokens[pos + 1:pos + 1 + k]])
            pos += 1 + k
        return V, F
    V, F = [], []
    with open(path) as fh:
        for line in fh:
            parts = line.split()
            if not parts:
                continue
            if parts[0] == "v":
                V.append([float(p) for p in parts[1:4]])
            elif parts[0] == "f":
                F.append([int(p.split("/")[0]) - 1 for p in parts[1:]])
    # SCRATCH FIX (round 17): face indices were already made 0-based above; the old second subtraction shifted them.
    return np.array(V, dtype=float), F


def boundary_edges(F):
    count = {}
    for f in F:
        for k in range(len(f)):
            a, b = f[k], f[(k + 1) % len(f)]
            key = (min(a, b), max(a, b))
            count[key] = count.get(key, 0) + 1
    return [e for e, c in count.items() if c == 1]


def loops(edges):
    parent = {}

    def find(x):
        while parent.setdefault(x, x) != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    for a, b in edges:
        parent[find(a)] = find(b)
    return len({find(v) for e in edges for v in e})


def densify(V, edges, spacing):
    pts = []
    for a, b in edges:
        p, q = V[a], V[b]
        n = max(2, int(math.ceil(np.linalg.norm(q - p) / spacing)))
        for t in np.linspace(0.0, 1.0, n, endpoint=False):
            pts.append(p + t * (q - p))
    return np.array(pts)


def angles_deg(P):
    out = []
    for k in range(4):
        u = P[(k + 1) % 4] - P[k]
        w = P[(k - 1) % 4] - P[k]
        c = np.dot(u, w) / (np.linalg.norm(u) * np.linalg.norm(w) + 1e-300)
        out.append(math.degrees(math.acos(max(-1.0, min(1.0, c)))))
    return out


def polyline_distance(points, V, edges):
    """Exact distance from each point to the polyline V[edges] (point-to-segment, minimum over segments)."""
    A = np.array([V[a] for a, _ in edges], dtype=float)
    B = np.array([V[b] for _, b in edges], dtype=float)
    AB = B - A
    L2 = np.maximum((AB * AB).sum(axis=1), 1e-300)
    out = np.empty(len(points))
    for start in range(0, len(points), 2000):
        P = points[start:start + 2000]
        t_seg = np.clip(((P[:, None, :] - A[None]) * AB[None]).sum(axis=2) / L2[None], 0.0, 1.0)
        closest = A[None] + t_seg[:, :, None] * AB[None]
        out[start:start + 2000] = np.sqrt(((P[:, None, :] - closest) ** 2).sum(axis=2)).min(axis=1)
    return out


def pct(values, q):
    return float(np.percentile(values, q)) if len(values) else float("nan")


def main():
    outdir, source, ratio = sys.argv[1], sys.argv[2], float(sys.argv[3])
    field = sys.argv[4] if len(sys.argv) > 4 else None
    S, SF = read_mesh(source)
    diag = float(np.linalg.norm(S.max(axis=0) - S.min(axis=0)))
    wanted = ratio * diag
    src_bnd = boundary_edges(SF)
    result = {"source": os.path.basename(source), "ratio": ratio, "diag": diag, "wanted": wanted,
              "source_loops": loops(src_bnd), "source_rim_edges": len(src_bnd)}
    result["source_rim_length"] = float(sum(np.linalg.norm(S[b] - S[a]) for a, b in src_bnd))
    result["source_rim_divisions_wanted"] = result["source_rim_length"] / wanted
    out_obj = os.path.join(outdir, "out.quad.obj")
    if not os.path.exists(out_obj) or os.path.getsize(out_obj) == 0:
        result["produced"] = False
    else:
        result["produced"] = True
        V, F = read_mesh(out_obj)
        quads = [f for f in F if len(f) == 4]
        result["quads"] = len(quads)
        P = np.array([[V[i] for i in f] for f in quads]) if quads else np.zeros((0, 4, 3))
        used = sorted({i for f in quads for i in f})
        val = {i: 0 for i in used}
        edge_set = set()
        for f in quads:
            for k in range(4):
                a, b = f[k], f[(k + 1) % 4]
                edge_set.add((min(a, b), max(a, b)))
        for a, b in edge_set:
            val[a] += 1
            val[b] += 1
        out_bnd = boundary_edges(quads)
        result["out_loops"] = loops(out_bnd)
        out_rim_len = np.array([np.linalg.norm(V[b] - V[a]) for a, b in out_bnd])
        result["out_rim_edges"] = len(out_bnd)
        if len(out_rim_len):
            result["out_rim_length_ratio_source"] = float(out_rim_len.sum()) / result["source_rim_length"]
            result["out_rim_edge_mean_share_wanted"] = float(out_rim_len.mean()) / wanted
            result["out_rim_edge_min_share_wanted"] = float(out_rim_len.min()) / wanted
            result["out_rim_edge_max_share_wanted"] = float(out_rim_len.max()) / wanted
        on_bnd = {v for e in out_bnd for v in e}
        interior = [v for v in used if v not in on_bnd]
        result["interior_vertices"] = len(interior)
        result["irregular_interior"] = sum(1 for v in interior if val[v] != 4)
        ang = np.array([a for p in P for a in angles_deg(p)]) if len(P) else np.zeros(0)
        result["angle_min"] = float(ang.min()) if len(ang) else float("nan")
        result["angle_max"] = float(ang.max()) if len(ang) else float("nan")
        result["angle_p5"] = pct(ang, 5)
        result["angle_p95"] = pct(ang, 95)
        lw = []
        for p in P:
            e = [np.linalg.norm(p[(k + 1) % 4] - p[k]) for k in range(4)]
            L = max((e[0] + e[2]) / 2.0, (e[1] + e[3]) / 2.0)
            W = min((e[0] + e[2]) / 2.0, (e[1] + e[3]) / 2.0)
            lw.append(L / max(W, 1e-300))
        lw = np.array(lw)
        result["lw_max"] = float(lw.max()) if len(lw) else float("nan")
        result["lw_median"] = pct(lw, 50)
        result["lw_p95"] = pct(lw, 95)
        edge_lengths = np.array([np.linalg.norm(V[b] - V[a]) for a, b in edge_set])
        result["edge_mean"] = float(edge_lengths.mean()) if len(edge_lengths) else float("nan")
        # rim distance, both directions, densified at 2% of the wanted quad edge
        # SCRATCH (round 17 revision): exact point-to-segment distances on samples at 0.2 percent of the wanted edge
        # (the earlier 2 percent sampling had a floor of 1 percent of the wanted edge).
        result["rim_sample_spacing_share_wanted"] = 0.002
        out_pts = densify(V, out_bnd, 0.002 * wanted)
        src_pts = densify(S, src_bnd, 0.002 * wanted)
        d_out_to_src = polyline_distance(out_pts, S, src_bnd) if len(out_pts) and len(src_bnd) else np.zeros(1)
        d_src_to_out = polyline_distance(src_pts, V, out_bnd) if len(src_pts) and len(out_bnd) else np.zeros(1)
        for name, d in (("rim_out_to_src", d_out_to_src), ("rim_src_to_out", d_src_to_out)):
            result[name + "_max"] = float(d.max())
            result[name + "_mean"] = float(d.mean())
            result[name + "_max_share_wanted"] = float(d.max() / wanted)
            result[name + "_max_share_diag"] = float(d.max() / diag)
            result[name + "_mean_share_wanted"] = float(d.mean() / wanted)
            result[name + "_mean_share_diag"] = float(d.mean() / diag)
            result[name + "_max_share_edge"] = float(d.max() / result["edge_mean"])
            result[name + "_mean_share_edge"] = float(d.mean() / result["edge_mean"])
        # angle to the field: quad edges against the four field directions of the nearest source face
        if field and os.path.exists(field) and len(quads):
            with open(field) as fh:
                head = fh.readline().split()
                rows = [list(map(float, line.split())) for line in fh if line.strip()]
            assert len(rows) == len(SF), ("rawfield rows", len(rows), len(SF))
            cent_src = np.array([S[f].mean(axis=0) for f in SF])
            tree = cKDTree(cent_src)
            cent_out = P.mean(axis=1)
            _, nearest = tree.query(cent_out)
            fa = []
            for p, fi in zip(P, nearest):
                tri = S[SF[fi][:3]]
                normal = np.cross(tri[1] - tri[0], tri[2] - tri[0])
                normal /= np.linalg.norm(normal) + 1e-300
                dirs = np.array(rows[fi]).reshape(-1, 3)
                dirs = [d - np.dot(d, normal) * normal for d in dirs]
                dirs = [d / (np.linalg.norm(d) + 1e-300) for d in dirs]
                for k in range(4):
                    e = p[(k + 1) % 4] - p[k]
                    e = e - np.dot(e, normal) * normal
                    if np.linalg.norm(e) == 0:
                        continue
                    e = e / np.linalg.norm(e)
                    best = min(math.degrees(math.acos(max(-1.0, min(1.0, abs(np.dot(e, d)))))) for d in dirs)
                    fa.append(best)
            fa = np.array(fa)
            result["field_angle_mean"] = float(fa.mean())
            result["field_angle_p95"] = pct(fa, 95)
            result["field_angle_max"] = float(fa.max())
        mesh_check = subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools", "CLAUDE_mesh_check.py"), out_obj],
                                    capture_output=True, text=True)
        line = [l for l in mesh_check.stdout.splitlines() if l.startswith("CLAUDE_MESH")]
        result["mesh_check"] = line[0] if line else "CLAUDE_MESH missing"
    with open(os.path.join(outdir, "check.json"), "w") as fh:
        json.dump(result, fh, indent=1, sort_keys=True)
    keys = ["produced", "quads", "out_loops", "source_loops", "irregular_interior", "angle_min", "angle_p5", "angle_max",
            "angle_p95", "lw_max", "lw_median", "lw_p95", "rim_out_to_src_max_share_wanted", "rim_src_to_out_max_share_wanted",
            "field_angle_mean", "field_angle_p95", "source_rim_divisions_wanted", "out_rim_edges",
            "rim_out_to_src_max_share_edge", "rim_src_to_out_max_share_edge"]
    print("CLAUDE_AB " + " ".join("%s=%s" % (k, result[k]) for k in keys if k in result))


if __name__ == "__main__":
    main()
