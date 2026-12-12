#!/usr/bin/env bash
set -euo pipefail
[[ $# == 1 && $1 == --execute ]]
: "${RUNNER_TEMP:?}" "${TURN_ID:?}"
exec > >(tee "$RUNNER_TEMP/$TURN_ID.log") 2>&1
python3 - <<'PY'
import csv, hashlib, json, os, re, shutil, signal, subprocess, tarfile
from pathlib import Path

root = Path(os.environ['RUNNER_TEMP']) / os.environ['TURN_ID']
out = Path(str(root) + '-result')
for p in (root, out / 'raw', out / 'resources'):
  p.mkdir(parents=True, exist_ok=True)
source_sha = 'b90fd081f7b84c54f5ca85691a5698450977fac5'
source_dir = Path(os.environ['GITHUB_WORKSPACE'])
gates = source_dir / '.agents/Directional/gates'
state = {'artifact': 15823763055, 'source': source_sha, 'comparator': 15811638805,
    'planned': 10, 'executed': 0, 'passed': 0, 'inherited_equal': 0,
    'postflight': False, 'compile': False, 'relink': False, 'repair': False}
rows = []

def require(ok, message):
  if not ok:
    raise RuntimeError(message)

def sha(p):
  with p.open('rb') as f:
    return hashlib.file_digest(f, 'sha256').hexdigest()

def verify(p, expected):
  require(sha(p) == expected, 'checksum mismatch: ' + str(p))

def inventory(p):
  return {str(f.relative_to(p)): sha(f) for f in p.rglob('*') if f.is_file()}

def package(p, digest):
  verify(p / 'SHA256SUMS', digest)
  expected = {}
  for line in (p / 'SHA256SUMS').read_text().splitlines():
    h, name = line.split('  ', 1)
    name = str(Path(name))
    require(name not in expected and not Path(name).is_absolute()
        and '..' not in Path(name).parts, 'invalid manifest path')
    expected[name] = h
  actual = inventory(p)
  actual.pop('SHA256SUMS')
  require(actual == expected, 'package inventory mismatch: ' + str(p))
  print('PACKAGE', p.name, 'files', len(expected), flush=True)
  return inventory(p)

def download(i, digest, dest):
  api = 'https://api.github.com/repos/' + os.environ['GITHUB_REPOSITORY'] + '/actions/artifacts/' + str(i)
  curl = ['curl', '-fsSL', '-H', 'Authorization: Bearer ' + os.environ['GH_TOKEN']]
  reply = subprocess.run(curl + [api], capture_output=True)
  require(reply.returncode == 0, "artifact metadata fetch failed")
  details = json.loads(reply.stdout)
  require(details['id'] == i and details['digest'] == 'sha256:' + digest and not details['expired'], 'artifact identity mismatch')
  z = root / (dest.name + '.zip')
  require(subprocess.run(curl + [api + '/zip', '-o', str(z)]).returncode == 0, 'artifact download failed')
  verify(z, digest)
  dest.mkdir()
  subprocess.run(['unzip', '-q', str(z), '-d', str(dest)], check=True)

def tsv(p):
  with p.open(newline='') as f:
    return list(csv.DictReader(f, delimiter='\t'))

def elapsed(p):
  line = next(l for l in p.read_text().splitlines() if 'Elapsed (wall clock) time' in l)
  value = 0.0
  for part in line.rsplit(': ', 1)[1].split(':'):
    value = 60 * value + float(part)
  return value

def normalize(data):
  data = data.replace(b'\r\n', b'\n')
  data = re.sub(rb'(?m)^(\[       OK \] [^\n]+) \([0-9]+ ms\)$', rb'\1 (TIME ms)', data)
  return re.sub(rb'(?m)^(\[----------\] 1 test from [^\n]+|\[==========\] 1 test from 1 test suite ran\.) \([0-9]+ ms total\)$', rb'\1 (TIME ms total)', data)

status = 1
try:
  require(os.environ['GITHUB_REPOSITORY'] == 'akashskypatel/Directional', 'repository mismatch')
  manifest = gates / 'Architecture_M6_CP3_CB262_TB221_Region_Quad_Separation_Certificate_Slice_Case_Manifest.tsv'
  verify(manifest, 'd638f0637aa612789511caa6107ac401ad5840c1ad4a0c28370926cf2159fde9')
  verify(gates / 'Architecture_M6_CP3_CB262_CB262B_TB221_Region_Pair_Intersection_Exact_Manifest.md', '1dc105ecc9b92f810c0133cfc8fc235a432fe5827de502d81e463f2cc0b172f1')
  old_manifest = gates / 'Architecture_M6_CP3_CB261_TB220_Four_Sided_Disc_Balanced_Embedding_Full_Gate_Case_Manifest.tsv'
  verify(old_manifest, '06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f')
  cases = tsv(manifest)
  old_cases = {r['test']: r for r in tsv(old_manifest)}
  require(len(cases) == 10 and len({r['test'] for r in cases}) == 10 and len(old_cases) == 1127, 'case inventory mismatch')
  require([int(r['row']) for r in cases] == list(range(1, 11)), 'row order mismatch')
  require([int(r['row']) for r in cases if r['test'] not in old_cases] == [6, 7, 8, 9, 10], 'new row mismatch')
  require([old_cases[r['test']]['row'] for r in cases[:5]] == ['1069', '1070', '1103', '1107', '1109'], 'inherited row mapping mismatch')
  for case in cases:
    require(case['kind'] == 'GUARD' and case['expect'] == 'PASS' and case['asserted_site'] == '-', 'unexpected case registration')
    if case['test'] in old_cases:
      require(all(v == old_cases[case['test']][k] for k, v in case.items() if k != 'row'), 'inherited registration mismatch')
  pkg, old = root / 'package', root / 'comparator'
  download(15823763055, 'f4b52b64dcb6ee757658638e603adde19b284767c400aa4a82622f2a547f3f94', pkg)
  download(15811638805, 'daedccc79c5312c9160c27aa57a194382dd870edfc7b5a61d5988427237cb5e1', old)
  before_pkg = package(pkg, '6ca19c229dc62400203f8f14b39807239dedc7906ec68ba4b95b693ca8511a40')
  require(len(before_pkg) == 29, 'candidate file count mismatch')
  before_old = package(old, '03c03fc08cf6d7370ec7935972f152ea46bfbd9ed63b013c38e273233edc949d')
  require(len(before_old) == 2263, 'comparator file count mismatch')
  meta = pkg / 'metadata'
  require((meta / 'source-commit.txt').read_text().strip() == source_sha, 'source mismatch')
  for name in ('build-exit-code.txt', 'preflight-exit-code.txt'):
    require((meta / name).read_text().strip() == '0', 'compile/preflight failed')
  for p in meta.glob('source-status-*.txt'):
    require(p.stat().st_size == 0, 'dirty compiled source')
  require(len(list(meta.glob('source-status-*.txt'))) == 5, 'missing source-status evidence')
  require({'runtimeExecution=false', 'exactArithmeticBackend=GMP'} <= set((meta / 'command-boundary.txt').read_text().splitlines()), 'compile boundary mismatch')
  archive = pkg / 'source' / ('source-' + source_sha + '.tar.gz')
  verify(archive, '6d6a4490edf7bd66f4f86197dc3b6587fed930e65a01983855b5016b6fb8c905')
  extracted = root / 'source'
  with tarfile.open(archive) as f:
    require(f.pax_headers.get('comment') == source_sha, 'archive commit mismatch')
    f.extractall(extracted, filter='data')
  source_blobs = {
    'include/directional/geometry/AssembledQuadMeshGeometry.h': (
      '7fd8eaed542f0c05aa913ba9107f90149a8f51ab', '808fc2b9e112b4af497847202935160d1218201437f42eb8b751b4af2961174e'),
    'src/geometry/AssembledQuadMeshGeometry.cpp': (
      'aa5192630b1e57cde8130c52ec7d45a011452590', '54741205e2a6299d95094028a75dc0c9c95359fecfde22de521e18623f02fa09'),
    'tests/SurfaceCellTracingDisplayTests.cpp': (
      'aa5c760ec078a5e79d36fadf427a285904f2aa6a', 'fb4dcaf8a7f0ee32af8530fdf2292fac37a023bdaafbb75aa0d86b0143b75e0a'),
    'include/directional/geometry/RegionQuadMeshChain.h': (
      '852f8974384f89bc5d4db0876f6fc75bf5151957', '45f01bb745cec06d035e37155c7d8b20016f8ef28c1dfda6f7abfd1539d404f1'),
    'src/geometry/RegionQuadMeshChain.cpp': (
      '0c738709959ec290313e2e4f0d4a6a8f7c68f1fe', 'b45161bad127748f6e7a25add13868e8d640ad6195e01c81de07185f6157cd53'),
  }
  for name, (blob, digest) in source_blobs.items():
    for base in (extracted, source_dir):
      path = base / name
      verify(path, digest)
      require(subprocess.check_output(['git', 'hash-object', '--no-filters', str(path)], text=True).strip() == blob, 'source blob mismatch: ' + name)
    print('SOURCE_BLOB', name, blob, digest, flush=True)
  state['source_blobs_verified'] = len(source_blobs)
  state['candidate_files'] = len(before_pkg) - 1
  state['comparator_files'] = len(before_old) - 1
  for p in (manifest, old_manifest, gates / 'Architecture_M6_CP3_CB262_CB262B_TB221_Region_Pair_Intersection_Exact_Manifest.md'):
    require(sha(extracted / p.relative_to(source_dir)) == sha(p), 'packaged frozen input mismatch')
  view = root / 'view'
  shutil.copytree(pkg / 'bin', view / 'bin', copy_function=shutil.copy2)
  shutil.copytree(extracted / 'benchmarks/fixtures', view / 'test-data/benchmarks/fixtures')
  before_view = inventory(view)
  for b in sorted({r['binary'] for r in cases}):
    p = view / 'bin' / b
    require(os.access(pkg / 'bin' / b, os.X_OK) and os.access(p, os.X_OK), 'nonexecutable package mode')
    deps = subprocess.check_output(['ldd', str(p)], text=True)
    require('not found' not in deps and 'libgmp.so' in deps and 'libgmpxx.so' in deps, 'missing GMP dependency')
    (out / ('dependencies-' + b + '.txt')).write_text(deps)
  old_ledger = {r['test']: r for r in tsv(old / 'ledger.tsv')}
  require(len(old_ledger) == 1127, 'comparator ledger count')
  require(all(r['verdict'] == 'PASS' and r['exit'] == '0' for r in old_ledger.values()), 'comparator is not all PASS')
  for case in cases[:5]:
    previous = old_ledger[case['test']]
    require(previous['row'] == old_cases[case['test']]['row'] and previous['identity'] == case['identity'] and previous['binary'] == case['binary'], 'comparator ledger mismatch')
    verify(old / 'raw' / (previous['row'] + '.log'), previous['log_sha256'])
  for case in cases:
    row, test, binary = case['row'], case['test'], case['binary']
    previous = old_ledger.get(test)
    cap = {'1': 89.48, '2': 91.04, '3': 30.0, '4': 30.0, '5': 30.0}.get(row, 600.0)
    if previous:
      require(previous['row'] == old_cases[test]['row'] and previous['identity'] == case['identity'] and previous['binary'] == binary and previous['verdict'] == 'PASS' and previous['exit'] == '0', 'comparator ledger mismatch')
      prior = old / 'raw' / (previous['row'] + '.log')
      verify(prior, previous['log_sha256'])
    work = root / 'run' / row
    work.mkdir(parents=True)
    raw, timing = out / 'raw' / (row + '.log'), out / 'resources' / (row + '.time.txt')
    cmd = ['/usr/bin/time', '-v', '-o', str(timing), 'env', 'GTEST_FAIL_IF_NO_TEST_SELECTED=1', 'GTEST_COLOR=no', str(view / 'bin' / binary), '--gtest_filter=' + test]
    with raw.open('wb') as f:
      proc = subprocess.Popen(cmd, cwd=work, stdout=f, stderr=subprocess.STDOUT, start_new_session=True)
      try:
        code = proc.wait(timeout=cap)
      except subprocess.TimeoutExpired:
        os.killpg(proc.pid, signal.SIGKILL)
        proc.wait()
        code = 124
    state['executed'] += 1
    data = raw.read_bytes()
    run = re.findall(rb'(?m)^\[ RUN      \] ([^\r\n]+)', data)
    ok = re.findall(rb'(?m)^\[       OK \] ([^\r\n]+) \([0-9]+ ms\)\r?$', data)
    good = code == 0 and run == ok == [test.encode()] and data.count(b'[  PASSED  ] 1 test.') == 1 and b'[  SKIPPED ]' not in data and b'[  FAILED  ]' not in data
    seconds = elapsed(timing) if code != 124 else None
    equal = 'new' if not previous else 'exact' if data == prior.read_bytes() else 'N1/N2' if normalize(data) == normalize(prior.read_bytes()) else 'different'
    result = dict(row=row, identity=case['identity'], test=test, binary=binary, comparator_row=previous['row'] if previous else '-', exit=code, verdict='PASS' if good else 'RED', equality=equal, wall_seconds=seconds, ceiling_seconds=cap, log_sha256=sha(raw))
    rows.append(result)
    print(json.dumps(result), flush=True)
    require(good and equal != 'different' and seconds is not None and seconds <= cap, 'STOP row ' + row)
    state['passed'] += 1
    state['inherited_equal'] += int(previous is not None)
  require(state['passed'] == 10 and state['inherited_equal'] == 5, 'slice count mismatch')
  status = 0
except Exception as e:
  state['error'] = str(e)
  print('STOP', str(e), flush=True)
finally:
  if all(name in globals() for name in ('before_pkg', 'before_old', 'before_view')):
    state['postflight'] = inventory(pkg) == before_pkg and inventory(old) == before_old and inventory(view) == before_view
  if not state['postflight']:
    status = 1
  (out / 'ledger.json').write_text(json.dumps(rows, indent=2) + '\n')
  (out / 'execution-boundary.json').write_text(json.dumps(state, indent=2) + '\n')
  (out / 'SHA256SUMS').write_text(''.join(h + '  ' + p + '\n' for p, h in sorted(inventory(out).items())))
  print(json.dumps(state), flush=True)
raise SystemExit(status)
PY
