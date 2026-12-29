# Scratch: makes transformed copies of genus_two (positions, field vectors, faces) for the uploaded-field runs.
# Field: rawfield, first line "4 244", then per face 12 numbers = 4 global unit vectors.
import math, os, sys
SRC = sys.argv[1]; FIELD = sys.argv[2]; OUT = sys.argv[3]
V, F = [], []
for line in open(SRC):
    p = line.split()
    if not p: continue
    if p[0] == 'v': V.append([float(x) for x in p[1:4]])
    elif p[0] == 'f': F.append([int(x.split('/')[0]) - 1 for x in p[1:]])
lines = open(FIELD).read().splitlines()
head, rows = lines[0], [list(map(float, l.split())) for l in lines[1:]]
assert len(rows) == len(F) and all(len(r) == 12 for r in rows)
def rot(axis, angle):
    n = math.sqrt(sum(a * a for a in axis)); x, y, z = (a / n for a in axis)
    c, s, t = math.cos(angle), math.sin(angle), 1 - math.cos(angle)
    return [[t*x*x+c, t*x*y-s*z, t*x*z+s*y], [t*x*y+s*z, t*y*y+c, t*y*z-s*x], [t*x*z-s*y, t*y*z+s*x, t*z*z+c]]
def apply(M, v): return [sum(M[i][k] * v[k] for k in range(3)) for i in range(3)]
def write(name, verts, faces, field_rows):
    d = os.path.join(OUT, name); os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, 'genus_two.obj'), 'w') as h:
        for v in verts: h.write('v %.17g %.17g %.17g\n' % tuple(v))
        for f in faces: h.write('f ' + ' '.join(str(i + 1) for i in f) + '\n')
    with open(os.path.join(d, 'genus_two.rawfield'), 'w') as h:
        h.write(head + '\n')
        for r in field_rows: h.write(' '.join('%.17g' % x for x in r) + '\n')
    print('wrote', d, len(verts), 'verts', len(faces), 'faces')
def field_apply(M):
    out = []
    for r in rows:
        vecs = [apply(M, r[k:k+3]) for k in range(0, 12, 3)]
        out.append([x for vec in vecs for x in vec])
    return out
I = [[1.0, 0, 0], [0, 1.0, 0], [0, 0, 1.0]]
R = rot((1, 2, 3), math.radians(37))
write('turned', [apply(R, v) for v in V], F, field_apply(R))
write('moved', [[v[0] + 3.7, v[1] - 2.1, v[2] + 5.3] for v in V], F, rows)
write('scaled100', [[100 * x for x in v] for v in V], F, rows)
write('scaled001', [[0.01 * x for x in v] for v in V], F, rows)
M = [[-1.0, 0, 0], [0, 1.0, 0], [0, 0, 1.0]]
write('mirrored', [apply(M, v) for v in V], [list(reversed(f)) for f in F], field_apply(M))
n = len(V)
perm = [n - 1 - i for i in range(n)]  # new index of old vertex i
newV = [None] * n
for i, v in enumerate(V): newV[perm[i]] = v
write('renumbered', newV, [[perm[i] for i in f] for f in F], rows)
