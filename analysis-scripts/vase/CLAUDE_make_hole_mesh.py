#!/usr/bin/env python3
# CLAUDE_make_hole_mesh.py OUT.obj (scratch, round 17). Unit square, Delaunay triangulation of a 16x16 grid plus a
# 32-gon circle of radius 0.01 at the centre; triangles whose centroid lies inside the circle are removed, so the hole
# is a smooth round 32-gon much smaller than one quad at ratio 0.10 (wanted quad edge about 0.14).
import sys
import numpy as np
from scipy.spatial import Delaunay

out = sys.argv[1]
R, C, N = 0.01, np.array([0.5, 0.5]), 32
grid = np.array([[i / 16.0, j / 16.0] for i in range(17) for j in range(17)])
ang = np.linspace(0.0, 2.0 * np.pi, N, endpoint=False)
circle = C + R * np.stack([np.cos(ang), np.sin(ang)], axis=1)
pts = np.vstack([grid, circle])
tri = Delaunay(pts)
keep = []
for s in tri.simplices:
    centroid = pts[s].mean(axis=0)
    if np.linalg.norm(centroid - C) < R:
        continue
    keep.append(s)
with open(out, "w") as fh:
    fh.write("# CLAUDE scratch hole mesh (round 17)\n")
    for p in pts:
        fh.write("v %.12g %.12g 0\n" % (p[0], p[1]))
    for s in keep:
        fh.write("f %d %d %d\n" % (s[0] + 1, s[1] + 1, s[2] + 1))
print("CLAUDE_HOLE_MESH vertices=%d triangles=%d" % (len(pts), len(keep)))
