#!/usr/bin/env python3
"""Helpers for the torus trial (scratch only, not part of the repository).

Subcommands:
  driver-src REF_DRIVER GUI_DIR OUT_CPP  generate the GUI-route driver from the reference driver
  flags COMPILE_DB                       shell-quoted compile flags of src/pipeline/RemeshPipeline.cpp
  classify RC STDOUT OBJ                 one TSV line: class, quads, obj_faces, code, stage, detail, diag
  check OBJ EXPECT CHI                   independent quad-mesh check of an OBJ, one line
  balance BASE_STDOUT CAND_STDOUT        side-balance receipt comparison (SIDEBAL lines)
  gate RESULTS_TSV                       reference gate on the base runs; exit 1 on failure
  summarize RESULTS_TSV RUNS_DIR         gate, pair, repeat and balance summary; exit 1 on failure
  selftest WORK_DIR                      offline checks of every subcommand above
"""
import json
import math
import os
import re
import shlex
import sys

OLD_GUI = '/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_bounded_trace/src/src/gui'
ANCHOR = 'std::printf("\\n");\n}\n\n} // namespace'
SIDEBAL_INSERT = r'''  if (std::getenv("CLAUDE_SIDE_BALANCE_DUMP") != nullptr) {  // scratch-only print
    std::size_t receiptIndex = 0U;
    for (const auto &receipt : base.certificate().sideBalances) {
      std::printf("SIDEBAL index=%zu outcome=%d regions=%zu four_sided=%zu spans=%zu "
                  "dev_before=%s dev_after=%s squares=%s\n",
                  receiptIndex++, static_cast<int>(receipt.outcome), receipt.regions.size(),
                  receipt.fourSidedRegions.size(), receipt.spans.size(),
                  receipt.deviationBefore.to_string().c_str(),
                  receipt.deviationAfter.to_string().c_str(),
                  receipt.sumOfSquaredChanges.to_string().c_str());
    }
  }
'''

REF_TOOLS_OK = True


def driver_src(ref_driver, gui_dir, out_cpp):
    with open(ref_driver) as handle:
        text = handle.read()
    count = text.count(OLD_GUI)
    if count != 4:
        raise SystemExit('driver-src: expected 4 GUI include prefixes, found %d' % count)
    text = text.replace(OLD_GUI, gui_dir)
    if text.count(ANCHOR) != 1:
        raise SystemExit('driver-src: side-balance anchor not found exactly once')
    text = text.replace(ANCHOR, 'std::printf("\\n");\n' + SIDEBAL_INSERT + '}\n\n} // namespace')
    if OLD_GUI in text or 'CLAUDE_bounded_trace/src' in text:
        raise SystemExit('driver-src: old tree path left in generated source')
    with open(out_cpp, 'w') as handle:
        handle.write(text)
    print('driver-src wrote %s' % out_cpp)


def flags(compile_db):
    with open(compile_db) as handle:
        entries = json.load(handle)
    for entry in entries:
        if not entry['file'].endswith('src/pipeline/RemeshPipeline.cpp'):
            continue
        args = shlex.split(entry['command'])
        out = []
        skip = False
        for arg in args[1:]:
            if skip:
                skip = False
                continue
            if arg in ('-o', '-MT', '-MF', '-MQ'):
                skip = True
                continue
            if arg in ('-c', '-MD', '-MMD') or arg.endswith('RemeshPipeline.cpp') or arg.endswith('.o'):
                continue
            out.append(arg)
        print(' '.join(shlex.quote(a) for a in out))
        return
    raise SystemExit('flags: no compile command for RemeshPipeline.cpp')


RESULT_RE = re.compile(r'^RESULT status=(\w+)(.*)$')
DIAG_RE = re.compile(r'^DIAG .*terminal_code=(\S*) terminal_stage=(\S*) terminal_detail=(.*)$')


def parse_result(stdout_path):
    results, diag = [], ''
    if not os.path.exists(stdout_path):
        return results, diag
    with open(stdout_path, errors='replace') as handle:
        for line in handle:
            line = line.rstrip('\n')
            match = RESULT_RE.match(line)
            if match:
                results.append((match.group(1), match.group(2)))
            if line.startswith('DIAG '):
                found = DIAG_RE.match(line)
                if found:
                    diag = 'code=%s;stage=%s;detail=%s' % found.groups()
    return results, diag


def field(text, key, nxt):
    match = re.search(r' %s=(.*?)(?= %s=|$)' % (key, nxt), text)
    return match.group(1) if match else ''


def obj_faces(path):
    if not os.path.exists(path):
        return -1
    count = 0
    with open(path) as handle:
        for line in handle:
            if line.startswith('f '):
                count += 1
    return count


def classify(rc, stdout_path, obj_path):
    rc = int(rc)
    results, diag = parse_result(stdout_path)
    faces = obj_faces(obj_path)
    cls, quads, code, stage, detail = '', '', '', '', ''
    if rc == 142:
        cls = 'TIMEOUT'
    elif rc > 128:
        cls = 'CRASH_SIGNAL_%d' % (rc - 128)
    elif rc == 2:
        cls = 'USAGE'
    elif len(results) != 1:
        cls = 'NO_RESULT' if rc == 0 else 'CRASH_NO_RESULT_RC_%d' % rc
    else:
        status, body = results[0]
        if status == 'produced':
            quads = field(body, 'quads', 'vertices')
            if rc != 0:
                cls = 'UNEXPECTED_RC_%d' % rc
            elif faces < 0:
                cls = 'PRODUCED_NO_FILE'
            elif str(faces) != quads:
                cls = 'COUNT_MISMATCH'
            else:
                cls = 'PRODUCED'
        elif status == 'refused':
            code = field(body, 'code', 'stage')
            stage = field(body, 'stage', 'detail')
            detail = field(body, 'detail', 'field_seconds')
            cls = 'REFUSED' if rc == 0 else 'UNEXPECTED_RC_%d' % rc
        else:
            cls = 'ERROR_RC_%d' % rc
    row = [cls, str(quads), str(faces), code, stage, detail, diag]
    print('\t'.join(s.replace('\t', ' ').replace('\n', ' ') for s in row))


def sub(a, b):
    return (a[0] - b[0], a[1] - b[1], a[2] - b[2])


def cross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def dot(a, b):
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]


def norm(a):
    return math.sqrt(dot(a, a))


def read_obj(path):
    verts, faces = [], []
    with open(path) as handle:
        for line in handle:
            parts = line.split()
            if not parts:
                continue
            if parts[0] == 'v' and len(parts) >= 4:
                verts.append(tuple(float(x) for x in parts[1:4]))
            elif parts[0] == 'f':
                idx = []
                for token in parts[1:]:
                    value = int(token.split('/')[0])
                    idx.append(value - 1 if value > 0 else len(verts) + value)
                faces.append(idx)
    return verts, faces


def find(parent, x):
    while parent[x] != x:
        parent[x] = parent[parent[x]]
        x = parent[x]
    return x


def check(obj_path, expect, chi_expected):
    verts, faces = read_obj(obj_path)
    reasons = []
    if not faces:
        print('verdict=INVALID reasons=no_faces file=%s' % obj_path)
        return
    nonquad = sum(1 for f in faces if len(f) != 4)
    if nonquad:
        reasons.append('nonquad=%d' % nonquad)
    if any(i < 0 or i >= len(verts) for f in faces for i in f):
        reasons.append('index_out_of_range')
        print('verdict=INVALID reasons=%s file=%s' % (';'.join(reasons), obj_path))
        return
    degenerate = sum(1 for f in faces if len(set(f)) < 4)
    used = set(i for f in faces for i in f)
    edges, directed, face_edges = {}, {}, {}
    for index, f in enumerate(faces):
        if len(f) != 4:
            continue
        for k in range(4):
            a, b = f[k], f[(k + 1) % 4]
            key = (min(a, b), max(a, b))
            edges[key] = edges.get(key, 0) + 1
            face_edges.setdefault(key, []).append(index)
            directed[(a, b)] = directed.get((a, b), 0) + 1
    nonmanifold = sum(1 for c in edges.values() if c > 2)
    boundary_keys = [k for k, c in edges.items() if c == 1]
    orient = sum(1 for c in directed.values() if c > 1)
    chi = len(used) - len(edges) + len(faces)
    parent = {}
    for a, b in boundary_keys:
        parent.setdefault(a, a)
        parent.setdefault(b, b)
        parent[find(parent, a)] = find(parent, b)
    loops = len(set(find(parent, v) for v in parent))
    lo = [min(v[d] for v in verts) for d in range(3)]
    hi = [max(v[d] for v in verts) for d in range(3)]
    diag = norm(sub(hi, lo)) or 1.0
    normals, collapsed, angles, reflex, flip_corner = [], 0, [], 0, 0
    for f in faces:
        if len(f) != 4 or len(set(f)) < 4:
            normals.append((0.0, 0.0, 0.0))
            continue
        pts = [verts[i] for i in f]
        n = [0.0, 0.0, 0.0]
        for k in range(4):
            a, b = pts[k], pts[(k + 1) % 4]
            n[0] += (a[1] - b[1]) * (a[2] + b[2])
            n[1] += (a[2] - b[2]) * (a[0] + b[0])
            n[2] += (a[0] - b[0]) * (a[1] + b[1])
        area = norm(n) / 2.0
        if area <= 1e-14 * diag * diag or min(norm(sub(pts[k], pts[(k + 1) % 4])) for k in range(4)) <= 1e-9 * diag:
            collapsed += 1
        length = norm(n) or 1.0
        unit = (n[0] / length, n[1] / length, n[2] / length)
        normals.append(unit)
        for k in range(4):
            prev, cur, nxt = pts[k - 1], pts[k], pts[(k + 1) % 4]
            u, v = sub(prev, cur), sub(nxt, cur)
            lu, lv = norm(u) or 1.0, norm(v) or 1.0
            angles.append(math.degrees(math.acos(max(-1.0, min(1.0, dot(u, v) / (lu * lv))))))
            turn = dot(cross(sub(cur, prev), sub(nxt, cur)), unit)
            if turn <= 0:
                reflex += 1
            if turn < -1e-12 * diag * diag:
                flip_corner += 1
    folded_neighbour = set()
    for key, owners in face_edges.items():
        if len(owners) != 2:
            continue
        p, q = owners
        if dot(normals[p], normals[q]) < -1e-9:
            folded_neighbour.update(owners)
    if nonquad:
        reasons.append('nonquad=%d' % nonquad)
    if degenerate:
        reasons.append('degenerate=%d' % degenerate)
    if nonmanifold:
        reasons.append('nonmanifold=%d' % nonmanifold)
    if orient:
        reasons.append('orientation_conflicts=%d' % orient)
    if collapsed:
        reasons.append('collapsed=%d' % collapsed)
    if folded_neighbour:
        reasons.append('folded_neighbour=%d' % len(folded_neighbour))
    if flip_corner:
        reasons.append('flipped_corner=%d' % flip_corner)
    if expect == 'closed' and boundary_keys:
        reasons.append('expected_closed_boundary_edges=%d' % len(boundary_keys))
    if expect == 'open' and not boundary_keys:
        reasons.append('expected_open_no_boundary')
    if chi_expected is not None and chi != chi_expected:
        reasons.append('chi=%d_expected_%d' % (chi, chi_expected))
    verdict = 'VALID' if not reasons else 'INVALID'
    print('verdict=%s reasons=%s V=%d E=%d F=%d chi=%d boundary_edges=%d boundary_loops=%d '
          'nonconvex_corners=%d angle_min=%.2f angle_max=%.2f expect=%s file=%s' % (
              verdict, ';'.join(reasons) or 'none', len(used), len(edges), len(faces), chi,
              len(boundary_keys), loops, reflex, min(angles) if angles else -1.0,
              max(angles) if angles else -1.0, expect, obj_path))


SIDEBAL_RE = re.compile(r'^SIDEBAL index=(\d+) (.*)$')


def receipts(path):
    rows = []
    if not os.path.exists(path):
        return None
    with open(path, errors='replace') as handle:
        for line in handle:
            match = SIDEBAL_RE.match(line.rstrip('\n'))
            if match:
                rows.append((int(match.group(1)), match.group(2)))
    return rows


def balance(base_path, cand_path):
    base, cand = receipts(base_path), receipts(cand_path)
    if base is None or cand is None:
        print('balance: missing stdout (base=%s cand=%s)' % (base is not None, cand is not None))
        return
    base_map = dict(base)
    cand_map = dict(cand)
    changed = []
    for index in sorted(set(base_map) | set(cand_map)):
        if base_map.get(index) != cand_map.get(index):
            changed.append(index)
    print('balance base_receipts=%d cand_receipts=%d changed=%d' % (len(base), len(cand), len(changed)))
    for index in changed:
        print('changed index=%d base=[%s] cand=[%s]' % (index, base_map.get(index, 'absent'),
                                                       cand_map.get(index, 'absent')))


REF = [('plane', 'auto', 256), ('cylinder', 'auto', 720), ('close_sheets', 'auto', 578),
       ('multi_face_seam', 'auto', 225), ('thin_bent_tube', 'auto', 600),
       ('sphere_prescribed', 'auto', 288), ('sphere_prescribed', 'upl', 216)]
FAILURE_PREFIXES = ('TIMEOUT', 'CRASH', 'NO_RESULT', 'ERROR', 'UNEXPECTED', 'COUNT_MISMATCH',
                    'PRODUCED_NO_FILE', 'USAGE')


def load_rows(path):
    rows = {}
    with open(path) as handle:
        header = handle.readline().rstrip('\n').split('\t')
        for line in handle:
            values = line.rstrip('\n').split('\t')
            row = dict(zip(header, values))
            rows[(row['side'], row['shape'], row['mode'], row['ratio'], row['rep'])] = row
    return rows


def summarize(results_path, runs_dir):
    rows = load_rows(results_path)
    gate_ok = True
    print('GATE base reference (auto/upl at 0.10):')
    for shape, mode, expected in REF:
        row = rows.get(('base', shape, mode, '0.10', '1'))
        got = row['class'] + ' quads=' + row['quads'] if row else 'NOT RUN'
        ok = bool(row) and row['class'] == 'PRODUCED' and row['quads'] == str(expected)
        gate_ok = gate_ok and ok
        print('  %-18s %-4s expected=%d got=%s %s' % (shape, mode, expected, got, 'OK' if ok else 'FAIL'))
    failures = [r for r in rows.values() if r['class'].startswith(FAILURE_PREFIXES)]
    invalid = [r for r in rows.values() if 'verdict=INVALID' in r.get('check', '')]
    print('INDEPENDENT MESH CHECK: produced=%d invalid=%d' % (
        sum(1 for r in rows.values() if r['class'] == 'PRODUCED'), len(invalid)))
    for r in invalid:
        print('  INVALID %s %s %s r%s rep%s: %s' % (r['side'], r['shape'], r['mode'], r['ratio'], r['rep'], r['check'][:300]))
    failures += invalid
    print('GATE %s' % ('PASS' if gate_ok else 'FAIL'))
    print('FAILURE-CLASS runs: %d' % len(failures))
    for r in failures:
        print('  %s %s %s r%s rep%s %s' % (r['side'], r['shape'], r['mode'], r['ratio'], r['rep'], r['class']))
    cases = sorted(set((r['shape'], r['mode'], r['ratio']) for r in rows.values()))
    print('PAIRS (base vs cand, rep 1):')
    for shape, mode, ratio in cases:
        b = rows.get(('base', shape, mode, ratio, '1'))
        c = rows.get(('cand', shape, mode, ratio, '1'))
        if not b or not c:
            print('  %s %s %s NOT RUN' % (shape, mode, ratio))
            continue
        if b['class'] == 'PRODUCED' and c['class'] == 'PRODUCED':
            same = open(os.path.join(runs_dir, 'base', '%s_%s_r%s_rep1' % (shape, mode, ratio), 'out.quad.obj'), 'rb').read() == open(os.path.join(runs_dir, 'cand', '%s_%s_r%s_rep1' % (shape, mode, ratio), 'out.quad.obj'), 'rb').read()
            verdict = 'IDENTICAL' if same else 'DIFFERS'
        elif b['class'] == 'REFUSED' and c['class'] == 'REFUSED' and (b['code'], b['stage'], b['detail']) == (c['code'], c['stage'], c['detail']):
            verdict = 'SAME_REFUSAL'
        else:
            verdict = 'DIFFERENT (%s / %s)' % (b['class'], c['class'])
        print('  %s %s r%s %s base=%s cand=%s' % (shape, mode, ratio, verdict, b['class'], c['class']))
    print('REPEATS (rep 1 vs rep 2):')
    for key in sorted(rows):
        if key[4] != '1':
            continue
        other = rows.get(key[:4] + ('2',))
        if other is None:
            continue
        print('  %s %s %s r%s class %s/%s' % (key[0], key[1], key[2], key[3], rows[key]['class'], other['class']))
    print('BALANCE per shape (base vs cand, rep 1 stdout):')
    for shape, mode, ratio in cases:
        b = os.path.join(runs_dir, 'base', '%s_%s_r%s_rep1' % (shape, mode, ratio), 'stdout.txt')
        c = os.path.join(runs_dir, 'cand', '%s_%s_r%s_rep1' % (shape, mode, ratio), 'stdout.txt')
        if os.path.exists(b) and os.path.exists(c):
            print('  %s %s r%s' % (shape, mode, ratio))
            balance(b, c)
    return 0 if (gate_ok and not failures) else 1


def gate(results_path):
    rows = load_rows(results_path)
    ok = True
    for shape, mode, expected in REF:
        row = rows.get(('base', shape, mode, '0.10', '1'))
        good = bool(row) and row['class'] == 'PRODUCED' and row['quads'] == str(expected)
        ok = ok and good
        print('gate %-18s %-4s expected=%d got=%s %s' % (
            shape, mode, expected, (row['class'] + ' ' + row['quads']) if row else 'NOT RUN',
            'OK' if good else 'FAIL'))
    print('GATE %s' % ('PASS' if ok else 'FAIL'))
    return 0 if ok else 1


def selftest(work):
    os.makedirs(work, exist_ok=True)
    fails = []

    def expect(label, got, want):
        if got != want:
            fails.append('%s: got %r want %r' % (label, got, want))
            print('SELFTEST FAIL %s: got %r want %r' % (label, got, want))
        else:
            print('SELFTEST ok %s' % label)

    fake = os.path.join(work, 'ref_driver.cpp')
    with open(fake, 'w') as handle:
        handle.write('#include "%s/a.cpp"\n#include "%s/b.cpp"\n#include "%s/c.cpp"\n#include "%s/d.cpp"\n'
                     % ((OLD_GUI,) * 4))
        handle.write('// CLAUDE_bounded_trace scratch driver (comment only)\n')
        handle.write('void dump_layout() {\n  std::printf("\\n");\n}\n\n} // namespace\n')
    out = os.path.join(work, 'driver.cpp')
    driver_src(fake, '/gui/dir', out)
    text = open(out).read()
    expect('driver-src replaces gui prefix', OLD_GUI in text, False)
    expect('driver-src inserts SIDEBAL', text.count('SIDEBAL index=%zu'), 1)

    def quad_obj(name, quads, extra=''):
        path = os.path.join(work, name)
        with open(path, 'w') as handle:
            handle.write('v 0 0 0\nv 1 0 0\nv 1 1 0\nv 0 1 0\n')
            for _ in range(quads):
                handle.write('f 1 2 3 4\n')
            handle.write(extra)
        return path

    def stdout(name, lines):
        path = os.path.join(work, name)
        with open(path, 'w') as handle:
            handle.write('\n'.join(lines) + '\n')
        return path

    def classify_line(rc, out_lines, obj):
        import io
        from contextlib import redirect_stdout
        buffer = io.StringIO()
        with redirect_stdout(buffer):
            classify(rc, stdout(out_lines[0], out_lines[1]), obj)
        return buffer.getvalue().strip().split('\t')[0]

    prod = quad_obj('p.obj', 2)
    expect('classify produced', classify_line(0, ('p1.txt', ['RESULT status=produced quads=2 vertices=4 bounded_retry=0 field_seconds=1.0 remesh_seconds=2.0']), prod), 'PRODUCED')
    expect('classify count mismatch', classify_line(0, ('p2.txt', ['RESULT status=produced quads=5 vertices=4 bounded_retry=0 field_seconds=1 remesh_seconds=2']), prod), 'COUNT_MISMATCH')
    expect('classify produced without file', classify_line(0, ('p3.txt', ['RESULT status=produced quads=2 vertices=4 bounded_retry=0 field_seconds=1 remesh_seconds=2']), os.path.join(work, 'none.obj')), 'PRODUCED_NO_FILE')
    expect('classify refused', classify_line(0, ('r1.txt', ['RESULT status=refused code=InvalidFrontBoundaryAuthority stage=tracing detail=a b c field_seconds=1 remesh_seconds=2']), prod), 'REFUSED')
    expect('classify timeout', classify_line(142, ('t1.txt', ['']), prod), 'TIMEOUT')
    expect('classify crash', classify_line(139, ('c1.txt', ['']), prod), 'CRASH_SIGNAL_11')
    expect('classify no result', classify_line(0, ('n1.txt', ['noise']), prod), 'NO_RESULT')
    expect('classify error', classify_line(1, ('e1.txt', ['RESULT status=error message="x" field_seconds=1 remesh_seconds=0']), prod), 'ERROR_RC_1')
    import io
    from contextlib import redirect_stdout
    buffer = io.StringIO()
    with redirect_stdout(buffer):
        classify(0, stdout('d1.txt', ['DIAG numeric_path=x executed_backend=y terminal_code=TC terminal_stage=TS terminal_detail=TD',
                                      'RESULT status=refused code=C stage=S detail=D field_seconds=1 remesh_seconds=2']), prod)
    expect('classify diag column', buffer.getvalue().strip().split('\t')[6], 'code=TC;stage=TS;detail=TD')

    grid = os.path.join(work, 'grid.obj')
    with open(grid, 'w') as handle:
        handle.write('v 0 0 0\nv 1 0 0\nv 2 0 0\nv 0 1 0\nv 1 1 0\nv 2 1 0\nv 0 2 0\nv 1 2 0\nv 2 2 0\n')
        handle.write('f 1 2 5 4\nf 2 3 6 5\nf 4 5 8 7\nf 5 6 9 8\n')

    def check_line(path, expect_kind, chi):
        import io
        from contextlib import redirect_stdout
        buffer = io.StringIO()
        with redirect_stdout(buffer):
            check(path, expect_kind, chi)
        return buffer.getvalue().strip()

    line = check_line(grid, 'open', 1)
    expect('check valid open grid', line.split()[0], 'verdict=VALID')
    flipped = os.path.join(work, 'flipped.obj')
    with open(flipped, 'w') as handle:
        handle.write(open(grid).read().replace('f 2 3 6 5', 'f 5 6 3 2'))
    expect('check orientation conflict', 'orientation_conflicts' in check_line(flipped, 'open', 1), True)
    tri = os.path.join(work, 'tri.obj')
    with open(tri, 'w') as handle:
        handle.write('v 0 0 0\nv 1 0 0\nv 0 1 0\nf 1 2 3\n')
    expect('check nonquad', 'nonquad=1' in check_line(tri, 'open', None), True)
    closed_grid = check_line(grid, 'closed', None)
    expect('check closed expectation fails on open grid', 'expected_closed_boundary_edges' in closed_grid, True)
    # True fold: the second quad doubles back over the first, so its normal reverses.
    fold = os.path.join(work, 'fold.obj')
    with open(fold, 'w') as handle:
        handle.write('v 0 0 0\nv 1 0 0\nv 0.5 0 0\nv 0 1 0\nv 1 1 0\nv 0.5 1 0\n')
        handle.write('f 1 2 5 4\nf 2 3 6 5\n')
    expect('check detects folded neighbour', 'folded_neighbour' in check_line(fold, 'open', None), True)

    a = stdout('bal_base.txt', ['SIDEBAL index=0 outcome=0 regions=2 four_sided=2 spans=4 dev_before=5 dev_after=3 squares=2',
                                'SIDEBAL index=1 outcome=0 regions=2 four_sided=2 spans=4 dev_before=1 dev_after=1 squares=0'])
    b = stdout('bal_cand.txt', ['SIDEBAL index=0 outcome=0 regions=2 four_sided=2 spans=4 dev_before=5 dev_after=3 squares=2',
                                'SIDEBAL index=1 outcome=0 regions=2 four_sided=2 spans=4 dev_before=1 dev_after=2 squares=1'])
    import io as _io
    from contextlib import redirect_stdout as _rs
    buf = _io.StringIO()
    with _rs(buf):
        balance(a, b)
    expect('balance counts one changed receipt', 'changed=1' in buf.getvalue(), True)

    print('SELFTEST %s (%d failures)' % ('PASS' if not fails else 'FAIL', len(fails)))
    return 0 if not fails else 1


def main(argv):
    if len(argv) < 2:
        print(__doc__)
        return 2
    cmd, args = argv[1], argv[2:]
    if cmd == 'driver-src':
        driver_src(*args)
    elif cmd == 'flags':
        flags(*args)
    elif cmd == 'classify':
        classify(*args)
    elif cmd == 'check':
        check(args[0], args[1], int(args[2]) if len(args) > 2 and args[2] != '-' else None)
    elif cmd == 'balance':
        balance(*args)
    elif cmd == 'summarize':
        return summarize(*args)
    elif cmd == 'gate':
        return gate(*args)
    elif cmd == 'selftest':
        return selftest(args[0])
    else:
        print('unknown subcommand %s' % cmd)
        return 2
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
