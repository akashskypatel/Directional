# Independent replay of the square-map work charge (RegionSquareMap.cpp, read-only reference).
# Exact arithmetic with fractions.Fraction; limbs = 64-bit limb counts of numerator + denominator.
import sys
from fractions import Fraction
from math import isqrt

def cdiv(a, b):  # C++ integer division (truncation toward zero), b > 0
    q = abs(a) // b
    return q if a >= 0 else -q

def bitlen(x):  # mpz_sizeinbase(x, 2) for x != 0
    return abs(x).bit_length() if x != 0 else 1

def limbs(q):
    n = abs(q.numerator); d = q.denominator
    return ((n.bit_length() + 63) // 64) + ((d.bit_length() + 63) // 64)

def scaled(v, e):
    return v * (Fraction(2) ** e) if e >= 0 else v / (Fraction(2) ** (-e))

def make_ops(W):
    def leading_exponent(v):
        return W + 1 - (bitlen(v.numerator) - bitlen(v.denominator))
    def round_down(v):
        e = leading_exponent(v)
        wide = scaled(v, e)
        return scaled(Fraction(wide.numerator // wide.denominator), -e)
    def sqrt_down(v):
        e = cdiv(leading_exponent(v) + W + 2, 2)
        wide = scaled(v, 2 * e)
        return scaled(Fraction(isqrt(wide.numerator // wide.denominator)), -e)
    return round_down, sqrt_down

class Budget:
    def __init__(self):
        self.total = 0
    def charge(self, a, b):  # operation_charge(u, v)
        self.total += (1 + limbs(a)) * (1 + limbs(b))
    def spend(self, k=1):
        self.total += k

def grid(m, hashed):
    count = (m + 1) * (m + 1)
    order = list(range(count))
    if hashed:
        order.sort(key=lambda k: ((k * 2654435761) % (1 << 32), k))
    rank_of = [0] * count
    for rank, k in enumerate(order):
        rank_of[k] = rank
    vid = lambda i, j: rank_of[j * (m + 1) + i]
    V = [None] * count
    for j in range(m + 1):
        for i in range(m + 1):
            x = 8 * i + (i * 7 + j * 13 + i * j) % 5 - 2
            y = 8 * j + (i * 11 + j * 5 + 3 * i * j) % 5 - 2
            z = ((2 * i - m) ** 2 + (2 * j - m) ** 2) // 4
            V[vid(i, j)] = (Fraction(x), Fraction(y), Fraction(z))
    tris = []
    for j in range(m):
        for i in range(m):
            p, q, r, s = vid(i, j), vid(i + 1, j), vid(i + 1, j + 1), vid(i, j + 1)
            if (i * 3 + j * 5 + i * j) % 2 == 0:
                tris += [(p, q, r), (p, r, s)]
            else:
                tris += [(p, q, s), (q, r, s)]
    boundary = []  # (vertex, side, corner, breakpoint t or None)
    for k in range(4):
        for t in range(m):
            v = vid(t, 0) if k == 0 else vid(m, t) if k == 1 else vid(m - t, m) if k == 2 else vid(0, m - t)
            boundary.append((v, k, t == 0, t))
    return V, tris, boundary

def square_corner(k):
    return (Fraction(1 if k in (1, 2) else 0), Fraction(1 if k >= 2 else 0))

def on_side(k, t):
    a, b = square_corner(k), square_corner((k + 1) % 4)
    return (a[0] + t * (b[0] - a[0]), a[1] + t * (b[1] - a[1]))

def sub(a, b):
    return tuple(x - y for x, y in zip(a, b))

def dot(a, b):
    return sum(x * y for x, y in zip(a, b))

def cross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])

def replay(m, hashed, W):
    round_down, sqrt_down = make_ops(W)
    V, tris, boundary = grid(m, hashed)
    B = Budget()
    B.spend(4 * (m + 1))          # breakpoint index entries, per side m + 1
    B.spend(4 * m)                 # boundary walk
    count = len(V)
    pos = [None] * count
    for (v, k, corner, t) in boundary:
        pos[v] = square_corner(k) if corner else on_side(k, Fraction(t, m))
    free = [v for v in range(count) if pos[v] is None]
    fi = {v: r for r, v in enumerate(free)}
    n = len(free)
    B.spend(n * n)
    M = [[Fraction(0)] * n for _ in range(n)]
    RX = [Fraction(0)] * n
    RY = [Fraction(0)] * n
    for tri in tris:
        B.spend(1)
        if not any(v in fi for v in tri):
            continue
        space = [V[v] for v in tri]
        normal = cross(sub(space[1], space[0]), sub(space[2], space[0]))
        twice_area = sqrt_down(dot(normal, normal))
        for k in range(3):
            if tri[k] not in fi:
                continue
            row = fi[tri[k]]
            toA = sub(space[(k + 1) % 3], space[k])
            toB = sub(space[(k + 2) % 3], space[k])
            lsA, lsB = dot(toA, toA), dot(toB, toB)
            lp = sqrt_down(lsA * lsB)
            inner = dot(toA, toB)
            half = twice_area / (lp + inner) if inner > 0 else (lp - inner) / twice_area
            for u, ls in ((tri[(k + 1) % 3], lsA), (tri[(k + 2) % 3], lsB)):
                w = round_down(half / sqrt_down(ls))
                M[row][row] += w
                if u in fi:
                    M[row][fi[u]] -= w
                else:
                    RX[row] += w * pos[u][0]
                    RY[row] += w * pos[u][1]
    for c in range(n):
        p = c
        while p < n and M[p][c] == 0:
            p += 1
        assert p < n, "singular"
        if p != c:
            M[p], M[c] = M[c], M[p]
            RX[p], RX[c] = RX[c], RX[p]
            RY[p], RY[c] = RY[c], RY[p]
        for r in range(c + 1, n):
            if M[r][c] == 0:
                continue
            f = M[r][c] / M[c][c]
            B.charge(M[r][c], M[c][c])
            for k in range(c, n):
                prod = f * M[c][k]
                B.charge(f, M[c][k])
                B.charge(M[r][k], prod)
                M[r][k] = M[r][k] - prod
            prod = f * RX[c]; B.charge(f, RX[c]); B.charge(RX[r], prod); RX[r] = RX[r] - prod
            prod = f * RY[c]; B.charge(f, RY[c]); B.charge(RY[r], prod); RY[r] = RY[r] - prod
    x = [Fraction(0)] * n
    y = [Fraction(0)] * n
    for r in range(n - 1, -1, -1):
        sx, sy = RX[r], RY[r]
        for k in range(r + 1, n):
            p = M[r][k] * x[k]; B.charge(M[r][k], x[k]); B.charge(sx, p); sx = sx - p
            p = M[r][k] * y[k]; B.charge(M[r][k], y[k]); B.charge(sy, p); sy = sy - p
        B.charge(sx, M[r][r]); x[r] = sx / M[r][r]
        B.charge(sy, M[r][r]); y[r] = sy / M[r][r]
    for r, v in enumerate(free):
        pos[v] = (x[r], y[r])
    for tri in tris:
        a, b, c = pos[tri[0]], pos[tri[1]], pos[tri[2]]
        abx = b[0] - a[0]; B.charge(b[0], a[0])
        acy = c[1] - a[1]; B.charge(c[1], a[1])
        aby = b[1] - a[1]; B.charge(b[1], a[1])
        acx = c[0] - a[0]; B.charge(c[0], a[0])
        first = abx * acy; B.charge(abx, acy)
        second = aby * acx; B.charge(aby, acx)
        B.charge(first, second)
    return B.total, n

if __name__ == "__main__":
    W = int(sys.argv[1])
    for hashed in (False, True):
        for m in [int(s) for s in sys.argv[2].split(",")]:
            total, n = replay(m, hashed, W)
            print("W=%d order=%s side=%d free=%d charge=%d" % (W, "hash" if hashed else "row", m, n, total), flush=True)
