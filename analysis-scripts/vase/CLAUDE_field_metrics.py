#!/usr/bin/env python3
# CLAUDE_field_metrics.py MESH FIELD SINGS STDOUT RATIO NAME [--header]   (scratch, round 19; field study, no product change)
# One TSV row per field. MESH: .off or .obj triangle mesh. FIELD: product rawfield (degree, count, 3*degree values per face).
# SINGS: product .sings (degree, count, then "vertex numerator" lines; fractional index = numerator / degree).
# STDOUT: product CLI stdout (energies are parsed from it). RATIO: lengthRatio; wanted edge = RATIO * bbox diagonal.
# Rim = boundary of the mesh. Rim share = distance(irregular point, rim) / wanted edge (point-to-segment distance).
# Rim alignment = for each boundary edge, the angle (deg, 0..45) between the edge and the nearest of the face's two
# independent field directions (lines, so an error of 0 means the field is tangent to the rim).
# Index check: sum of numerators / 4 over interior singularities compared with chi = V - E + F (boundary-aligned Poincare-Hopf).
import re
import sys
import numpy as np

def read_mesh(path):
    if path.lower().endswith(".off"):
        lines = [ln.strip() for ln in open(path) if ln.strip()]
        assert lines[0].startswith("OFF"), path
        nv, nf = (int(x) for x in lines[1].split()[:2])
        V = np.array([[float(x) for x in lines[2 + i].split()[:3]] for i in range(nv)])
        F = [[int(x) for x in lines[2 + nv + i].split()[1:4]] for i in range(nf)]
        return V, np.array(F, dtype=int)
    V, F = [], []
    for ln in open(path):
        p = ln.split()
        if not p:
            continue
        if p[0] == "v":
            V.append([float(x) for x in p[1:4]])
        elif p[0] == "f":
            idx = [int(t.split("/")[0]) - 1 for t in p[1:]]
            assert len(idx) == 3, "non-triangle face in " + path
            F.append(idx)
    return np.array(V), np.array(F, dtype=int)

def read_rawfield(path):
    toks = open(path).read().split()
    deg, cnt = int(toks[0]), int(toks[1])
    vals = np.array([float(x) for x in toks[2:2 + cnt * 3 * deg]]).reshape(cnt, 3 * deg)
    d0 = vals[:, 0:3] / np.linalg.norm(vals[:, 0:3], axis=1, keepdims=True)
    d1 = vals[:, 3:6] / np.linalg.norm(vals[:, 3:6], axis=1, keepdims=True)
    return deg, d0, d1

def read_sings(path):
    toks = open(path).read().split()
    deg, cnt = int(toks[0]), int(toks[1])
    pairs = [(int(toks[2 + 2 * i]), int(toks[3 + 2 * i])) for i in range(cnt)]
    return deg, pairs

def seg_dist(p, A, B):
    AB = B - A
    t = np.clip(np.einsum("ij,ij->i", p - A, AB) / np.einsum("ij,ij->i", AB, AB), 0.0, 1.0)
    return np.linalg.norm(A + t[:, None] * AB - p, axis=1)

def main():
    mesh, field, sings, stdout, ratio, name = sys.argv[1:7]
    header = "--header" in sys.argv
    V, F = read_mesh(mesh)
    nV, nF = len(V), len(F)
    edges = {}
    for fi, (a, b, c) in enumerate(F):
        for u, w in ((a, b), (b, c), (c, a)):
            edges.setdefault((min(u, w), max(u, w)), []).append(fi)
    nE = len(edges)
    chi = nV - nE + nF
    bnd = [(k, v[0]) for k, v in edges.items() if len(v) == 1]
    bnd_edges = np.array([k for k, _ in bnd], dtype=int) if bnd else np.zeros((0, 2), dtype=int)
    bnd_verts = set(bnd_edges.ravel().tolist())
    diag = float(np.linalg.norm(V.max(axis=0) - V.min(axis=0)))
    wanted = float(ratio) * diag
    deg, d0, d1 = read_rawfield(field)
    sdeg, pairs = read_sings(sings)
    assert deg == 4 and sdeg == 4, (deg, sdeg)
    txt = open(stdout).read()
    m = re.search(r"using (\S+)", txt)
    method = m.group(1) if m else "?"
    m = re.search(r"with (\d+) alignment constraints", txt)
    K = m.group(1) if m else "na"
    def energy(label):
        m = re.search(label + r" ([0-9.eE+-]+)", txt)
        return m.group(1) if m else "na"
    Es = energy("smoothness energy")
    Ec, Eb, Ef = energy("curvature alignment"), energy("boundary alignment"), energy("sharp-feature alignment")
    if bnd_edges.shape[0]:
        A = V[bnd_edges[:, 0]]
        B = V[bnd_edges[:, 1]]
    shares, items, n_int, sum_int, sum_all = [], [], 0, 0, 0
    for vid, num in pairs:
        p = V[vid][None, :]
        on_rim = vid in bnd_verts
        if bnd_edges.shape[0] and not on_rim:
            dr = float(seg_dist(p, A, B).min())
        elif on_rim:
            dr = 0.0
        else:
            dr = float("nan")
        sh = dr / wanted if dr == dr else float("nan")
        shares.append(sh)
        items.append("%d:%+d:%.3f" % (vid, num, sh))
        sum_all += num
        if not on_rim:
            n_int += 1
            sum_int += num
    if shares and all(s == s for s in shares):
        smin, smean = min(shares), float(np.mean(shares))
    else:
        smin = smean = float("nan")
    if bnd_edges.shape[0]:
        errs = []
        for k, fi in bnd:
            t = V[k[1]] - V[k[0]]
            t = t / np.linalg.norm(t)
            e = [np.degrees(np.arccos(min(1.0, abs(float(t @ d))))) for d in (d0[fi], d1[fi])]
            errs.append(min(e))
        errs = np.array(errs)
        al_mean, al_p90, al_max = float(errs.mean()), float(np.percentile(errs, 90)), float(errs.max())
    else:
        al_mean = al_p90 = al_max = float("nan")
    cols = [("name", name), ("method", method), ("K", K), ("Es", Es), ("Ec", Ec), ("Eb", Eb), ("Ef", Ef),
            ("n_sing", len(pairs)), ("n_int", n_int), ("n_bnd_sing", len(pairs) - n_int),
            ("sum_int_over4", "%.3f" % (sum_int / 4.0)), ("sum_all_over4", "%.3f" % (sum_all / 4.0)),
            ("chi", chi), ("boundary_edges", len(bnd)), ("wanted", "%.6f" % wanted),
            ("share_min", "%.3f" % smin), ("share_mean", "%.3f" % smean),
            ("align_mean_deg", "%.2f" % al_mean), ("align_p90_deg", "%.2f" % al_p90), ("align_max_deg", "%.2f" % al_max),
            ("points", " ".join(items))]
    if header:
        print("\t".join(k for k, _ in cols))
    print("\t".join(str(v) for _, v in cols))

if __name__ == "__main__":
    main()
