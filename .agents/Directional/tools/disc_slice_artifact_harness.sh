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
source_sha = 'b63d5a2332332771373ef1ae6bebc0066b453a67'
source_dir = Path(os.environ['GITHUB_WORKSPACE'])
gates = source_dir / '.agents/Directional/gates'
state = {'artifact': 15792117956, 'source': source_sha, 'comparator': 15780961441,
    'planned': 22, 'executed': 0, 'passed': 0, 'inherited_equal': 0,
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
  manifest = gates / 'Architecture_M6_CP3_CB260_TB219_Four_Sided_Disc_Balanced_Parameters_Disc_Slice_Case_Manifest.tsv'
  verify(manifest, 'e6e37403d0dbae7cd6b12ca918af2b414de610962be8458ca839ee909ec2ea99')
  verify(gates / 'Architecture_M6_CP3_CB260_CB261_TB219_TB220_Four_Sided_Disc_Balanced_Embedding_Exact_Manifest.md', '88dcc55d5eeb7ddda1d94ec3afc29b9b1e82ae7252a20ffeff66ff592f1699b0')
  old_manifest = gates / 'Architecture_M6_CP3_CB259_TB218_Four_Sided_Disc_Embedding_Shape_Census_Full_Gate_Case_Manifest.tsv'
  verify(old_manifest, 'cf7ad225ba3b56e8f66161047881cb069ffe5d7d4893b9d2d5986c96bfd321f3')
  cases = tsv(manifest)
  old_cases = {r['test']: r for r in tsv(old_manifest)}
  require(len(cases) == 22 and len({r['test'] for r in cases}) == 22 and len(old_cases) == 1125, 'case inventory mismatch')
  require([int(r['row']) for r in cases] == list(range(1, 23)), 'row order mismatch')
  require([int(r['row']) for r in cases if r['test'] not in old_cases] == [9, 10], 'new row mismatch')
  for case in cases:
    require(case['kind'] == 'GUARD' and case['expect'] == 'PASS' and case['asserted_site'] == '-', 'unexpected case registration')
    if case['test'] in old_cases:
      require(all(v == old_cases[case['test']][k] for k, v in case.items() if k != 'row'), 'inherited registration mismatch')
  pkg, old = root / 'package', root / 'comparator'
  download(15792117956, '5438170b8a6592d0888e2a56906e80eb5477babdfea1d67c3dfc63e0a9e57a3c', pkg)
  download(15780961441, '54681eb8e7d77eeb898b4e60e4646f01cfde366b0ea061c3c9e1d30c6dc4d5ab', old)
  before_pkg = package(pkg, 'd10b9ed0c5587ec46a532aab1fc4d9bcd9ee49b09a05c7fd739534b4e25bc149')
  before_old = package(old, '6277f54660b60628b78e736334add65b0c7121e07eec8d75de164003b4962014')
  meta = pkg / 'metadata'
  require((meta / 'source-commit.txt').read_text().strip() == source_sha, 'source mismatch')
  for name in ('build-exit-code.txt', 'preflight-exit-code.txt'):
    require((meta / name).read_text().strip() == '0', 'compile/preflight failed')
  for p in meta.glob('source-status-*.txt'):
    require(p.stat().st_size == 0, 'dirty compiled source')
  require(len(list(meta.glob('source-status-*.txt'))) == 5, 'missing source-status evidence')
  require({'runtimeExecution=false', 'exactArithmeticBackend=GMP'} <= set((meta / 'command-boundary.txt').read_text().splitlines()), 'compile boundary mismatch')
  archive = pkg / 'source' / ('source-' + source_sha + '.tar.gz')
  verify(archive, 'f350ea678857994cf63265fe1eeb04ee0f7ad6c884ef41fe220c18465824d3ff')
  extracted = root / 'source'
  with tarfile.open(archive) as f:
    f.extractall(extracted, filter='data')
  for p in (manifest, old_manifest):
    require(sha(extracted / p.relative_to(source_dir)) == sha(p), 'packaged frozen input mismatch')
  view = root / 'view'
  shutil.copytree(pkg / 'bin', view / 'bin', copy_function=shutil.copy2)
  shutil.copytree(extracted / 'benchmarks/fixtures', view / 'test-data/benchmarks/fixtures')
  before_view = inventory(view)
  for b in sorted({r['binary'] for r in cases}):
    p = view / 'bin' / b
    require(os.access(pkg / 'bin' / b, os.X_OK) and os.access(p, os.X_OK), 'nonexecutable package mode')
    deps = subprocess.check_output(['ldd', str(p)], text=True)
    require('not found' not in deps and 'libgmp' in deps, 'missing GMP dependency')
    (out / ('dependencies-' + b + '.txt')).write_text(deps)
  old_ledger = {r['test']: r for r in tsv(old / 'ledger.tsv')}
  require(len(old_ledger) == 1125, 'comparator ledger count')
  for case in cases:
    row, test, binary = case['row'], case['test'], case['binary']
    previous = old_ledger.get(test)
    cap = 329.54 if row == '10' else 600.0
    if previous:
      require(previous['row'] == old_cases[test]['row'] and previous['identity'] == case['identity'] and previous['binary'] == binary and previous['verdict'] == 'PASS' and previous['exit'] == '0', 'comparator ledger mismatch')
      prior = old / 'raw' / (previous['row'] + '.log')
      verify(prior, previous['log_sha256'])
      cap = min(600.0, max(30.0, 2 * elapsed(old / 'resources' / (previous['row'] + '.time.txt'))))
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
  require(state['passed'] == 22 and state['inherited_equal'] == 20, 'slice count mismatch')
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
