import math, struct, sys, zlib
# Usage: CLAUDE_mesh_picture.py SOURCE.obj QUADS.obj OUT.png  (plain wireframe, front view x-z, no dependencies)
def read_obj(path):
    v, f = [], []
    for line in open(path):
        p = line.split()
        if not p: continue
        if p[0] == 'v': v.append(tuple(float(x) for x in p[1:4]))
        elif p[0] == 'f': f.append(tuple(int(x.split('/')[0]) - 1 for x in p[1:]))
    return v, f
src_v, src_f = read_obj(sys.argv[1])
q_v, q_f = read_obj(sys.argv[2])
W, H, S = 720, 480, 80.0
img = bytearray(b'\xff' * W * H * 3)
def put(x, y, c):
    if 0 <= x < W and 0 <= y < H:
        i = (y * W + x) * 3; img[i:i+3] = bytes(c)
def proj(p):  # view along -y: horizontal x, vertical z
    return W / 2 + S * (p[0] + 0.5), H / 2 - S * (p[2] + 0.2)
def line(a, b, c):
    (x0, y0), (x1, y1) = proj(a), proj(b)
    n = int(max(abs(x1 - x0), abs(y1 - y0))) + 1
    for k in range(n + 1):
        t = k / n; put(int(round(x0 + (x1 - x0) * t)), int(round(y0 + (y1 - y0) * t)), c)
for a, b, c, d in [tuple(f) if len(f) == 4 else (f[0], f[1], f[2], f[0]) for f in q_f]:
    for p, r in ((a, b), (b, c), (c, d), (d, a)):
        line(q_v[p], q_v[r], (30, 60, 160))
for f in src_f:
    for p, r in zip(f, f[1:] + f[:1]):
        line(src_v[p], src_v[r], (220, 40, 40))
raw = b''.join(b'\x00' + bytes(img[y * W * 3:(y + 1) * W * 3]) for y in range(H))
def chunk(tag, data): return struct.pack('>I', len(data)) + tag + data + struct.pack('>I', zlib.crc32(tag + data) & 0xffffffff)
png = b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', W, H, 8, 2, 0, 0, 0)) + chunk(b'IDAT', zlib.compress(raw, 9)) + chunk(b'IEND', b'')
open(sys.argv[3], 'wb').write(png)
print('wrote', sys.argv[3], 'quads', len(q_f), 'source faces', len(src_f), 'blue=quad edges red=source edges (front view x-z)')
