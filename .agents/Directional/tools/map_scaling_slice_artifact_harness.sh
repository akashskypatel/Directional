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
for p in (root, out / 'raw', out / 'resources', out / 'receipts'):
    p.mkdir(parents=True, exist_ok=True)
source_sha = '53b30bb01cb940d6c41dbc55f176f34c0c76c536'
workspace = Path(os.environ['GITHUB_WORKSPACE'])
gates = workspace / '.agents/Directional/gates'
state = dict(artifact=15854196850, source=source_sha, comparator=15834833236,
             planned=13, executed=0, passed=0, inherited_equal=0, receipt_equal=0,
             receipt_mismatch=0, postflight=False, compile=False, configure=False,
             relink=False, repair=False, benchmark=False)
rows = []

def require(ok, message):
    if not ok:
        raise RuntimeError(message)

def sha(p):
    with p.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()

def verify(p, digest):
    require(sha(p) == digest, 'checksum mismatch: ' + str(p))

def inventory(p):
    return {str(f.relative_to(p)): sha(f) for f in p.rglob('*') if f.is_file()}

def package(p, digest, count):
    verify(p / 'SHA256SUMS', digest)
    expected = {}
    for line in (p / 'SHA256SUMS').read_text().splitlines():
        h, name = line.split('  ', 1)
        name = str(Path(name))
        require(name not in expected and not Path(name).is_absolute() and '..' not in Path(name).parts, 'invalid manifest path')
        expected[name] = h
    actual = inventory(p)
    require(len(expected) == count and {k:v for k,v in actual.items() if k != 'SHA256SUMS'} == expected, 'package inventory mismatch')
    print('PACKAGE', p.name, len(expected), flush=True)
    return actual

def download(i, digest, dest):
    api = 'https://api.github.com/repos/' + os.environ['GITHUB_REPOSITORY'] + '/actions/artifacts/' + str(i)
    curl = ['curl', '-fsSL', '-H', 'Authorization: Bearer ' + os.environ['GH_TOKEN']]
    reply = subprocess.run(curl + [api], capture_output=True, check=True)
    details = json.loads(reply.stdout)
    require(details['id'] == i and details['digest'] == 'sha256:' + digest and not details['expired'], 'artifact identity mismatch')
    z = root / (dest.name + '.zip')
    subprocess.run(curl + [api + '/zip', '-o', str(z)], check=True)
    verify(z, digest)
    dest.mkdir()
    subprocess.run(['unzip', '-q', str(z), '-d', str(dest)], check=True)

def tsv(p):
    with p.open(newline='') as f:
        return list(csv.DictReader(f, delimiter='\t'))

def normalize(data):
    data = data.replace(b'\r\n', b'\n')
    data = re.sub(rb'(?m)^(\[       OK \] [^\n]+) \([0-9]+ ms\)$', rb'\1 (ms)', data)
    return re.sub(rb'(?m)^(\[----------\] 1 test from [^\n]+|\[==========\] 1 test from 1 test suite ran\.) \([0-9]+ ms total\)$', rb'\1 (ms total)', data)

def elapsed(p):
    line = next(l for l in p.read_text().splitlines() if 'Elapsed (wall clock) time' in l)
    value = 0.0
    for part in line.rsplit(': ', 1)[1].split(':'):
        value = 60 * value + float(part)
    return value

status = 1
try:
    require(os.environ['GITHUB_REPOSITORY'] == 'akashskypatel/Directional', 'repository mismatch')
    manifest = gates / 'Architecture_M6_CP3_CB263_TB222_Region_Map_Scaling_Census_Slice_Case_Manifest.tsv'
    exact = gates / 'Architecture_M6_CP3_CB263_TB222_Region_Map_Scaling_Census_Exact_Manifest.md'
    old_manifest = gates / 'Architecture_M6_CP3_CB262B_TB221_Region_Pair_Intersection_Full_Gate_Case_Manifest.tsv'
    verify(manifest, '54a050789aed4d1dea71a81ac3ce1342ce42fc63812408d92e2dfec36fe7d365')
    verify(exact, 'eb9d54ed9590989f666dbb5ae4cbadaa64d39642e8b439a18e6a79b811b194e9')
    verify(old_manifest, '080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296')
    cases, old_cases = tsv(manifest), tsv(old_manifest)
    require(len(cases) == 13 and len({r['test'] for r in cases}) == 13 and len(old_cases) == 1134, 'case inventory mismatch')
    require([int(r['row']) for r in cases] == list(range(1,14)), 'row order mismatch')
    for case in cases:
        require((case['kind'], case['expect'], case['asserted_site'], case['binary']) == ('GUARD','PASS','-','directional_compiled_api_tests'), 'unexpected registration')
    for case, previous in zip(cases[:7], old_cases[-7:]):
        require(all(case[k] == previous[k] for k in case if k != 'row'), 'inherited registration mismatch')
    require(not {r['test'] for r in cases[7:]} & {r['test'] for r in old_cases}, 'census registration not new')
    expected = {}
    prior_hashes = {}
    for line in exact.read_text().splitlines():
        m = re.fullmatch(r'\| (\d+) \| (\d+) \| `([^`]+)` \| (\d+) \| `([0-9a-f]{64})` \| `([0-9a-f]{64})` \|', line)
        if m:
            row, oldrow, test, size, rawhash, normhash = m.groups()
            prior_hashes[row] = (oldrow, test, int(size), rawhash, normhash)
        m = re.match(r'^\| (\d+) \| `([^`]+)` \| `(RegionSquareMapScaling [^`]+)` \|', line)
        if m:
            row, test, receipt = m.groups()
            expected[row] = (test, receipt.encode())
    require(set(prior_hashes) == set('1234567') and set(expected) == {'8','9','10','11','12','13'}, 'frozen receipt inventory mismatch')
    pkg, old = root / 'package', root / 'comparator'
    download(15854196850, '73f9225e6060f7e3692156c1cf9f1e7e8f299bec47c08f8f0803bf75335db1c6', pkg)
    download(15834833236, '3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca', old)
    before_pkg = package(pkg, '4aa319e7a96dbc3391caa40736cb0fa62dd7404051129c999c9127322c84e44b', 28)
    before_old = package(old, '52ef338c7cca62c45716991b59fe4f91fc26150931343ae8e945cb6735be7dae', 2276)
    meta = pkg / 'metadata'
    require((meta / 'source-commit.txt').read_text().strip() == source_sha, 'source mismatch')
    require(all((meta / n).read_text().strip() == '0' for n in ('build-exit-code.txt','preflight-exit-code.txt')), 'compile/preflight failed')
    require(len(list(meta.glob('source-status-*.txt'))) == 5 and all(p.stat().st_size == 0 for p in meta.glob('source-status-*.txt')), 'dirty source')
    require({'runtimeExecution=false','exactArithmeticBackend=GMP'} <= set((meta / 'command-boundary.txt').read_text().splitlines()), 'compile boundary mismatch')
    archive = pkg / 'source' / ('source-' + source_sha + '.tar.gz')
    verify(archive, '1bf0a75db847ce290d8b070b7c4f71a0a1f5309c0d2c835a125ff1b8b71a4306')
    extracted = root / 'source'
    with tarfile.open(archive) as f:
        require(f.pax_headers.get('comment') == source_sha, 'archive commit mismatch')
        f.extractall(extracted, filter='data')
    tests = 'tests/SurfaceCellTracingDisplayTests.cpp'
    for base in (extracted, workspace):
        verify(base / tests, '334f373d0b6a62fcf9d26d2f62326d9bea9fae16b038b6de6e10aedc72b3eae7')
        require(subprocess.check_output(['git','hash-object','--no-filters',str(base / tests)], text=True).strip() == '953cfcdfcd8e9c1aa3300aab008197d582465998', 'test blob mismatch')
    for p in (manifest, exact, old_manifest):
        require(sha(extracted / p.relative_to(workspace)) == sha(p), 'packaged frozen input mismatch')
    view = root / 'view'
    shutil.copytree(pkg / 'bin', view / 'bin', copy_function=shutil.copy2)
    shutil.copytree(extracted / 'benchmarks/fixtures', view / 'test-data/benchmarks/fixtures')
    before_view = inventory(view)
    before_source = inventory(extracted)
    binary = view / 'bin' / 'directional_compiled_api_tests'
    require(os.access(binary, os.X_OK) and os.access(pkg / 'bin' / binary.name, os.X_OK), 'missing executable mode')
    deps = subprocess.check_output(['ldd',str(binary)], text=True)
    require('not found' not in deps and 'libgmp.so' in deps and 'libgmpxx.so' in deps, 'GMP dependency mismatch')
    (out / 'dependencies.txt').write_text(deps)
    old_ledger = {r['row']:r for r in tsv(old / 'ledger.tsv')}
    require(len(old_ledger) == 1134 and all(r['verdict'] == 'PASS' and r['exit'] == '0' for r in old_ledger.values()), 'comparator ledger mismatch')
    for case in cases[:7]:
        oldrow,test,size,rawhash,normhash = prior_hashes[case['row']]
        prior = old / 'raw' / (oldrow + '.log')
        prev = old_ledger[oldrow]
        require(test == case['test'] == prev['test'] and prev['identity'] == case['identity'] and prev['binary'] == case['binary'] and prev['log_sha256'] == rawhash and prior.stat().st_size == size, 'prior identity mismatch')
        verify(prior, rawhash)
        require(hashlib.sha256(normalize(prior.read_bytes())).hexdigest() == normhash, 'prior normalized hash mismatch')
    state['preflight'] = True
    template = normalize((old / 'raw/1128.log').read_bytes())
    receipt_pattern = rb'RegionSquareMapScaling order=(row|hash) side=\d+ freeVertices=\d+ triangles=\d+ work=\d+ maxNumeratorBits=\d+ maxDenominatorBits=\d+ minDenominatorBits=\d+ totalBits=\d+'
    for case in cases:
        row,test = case['row'],case['test']
        work = root / 'run' / row
        work.mkdir(parents=True)
        raw,timing = out / 'raw' / (row+'.log'),out / 'resources' / (row+'.time.txt')
        cmd = ['/usr/bin/time','-v','-o',str(timing),'env','GTEST_FAIL_IF_NO_TEST_SELECTED=1','GTEST_COLOR=no',str(binary),'--gtest_filter='+test]
        with raw.open('wb') as f:
            proc = subprocess.Popen(cmd,cwd=work,stdout=f,stderr=subprocess.STDOUT,start_new_session=True)
            try:
                code = proc.wait(timeout=600)
            except subprocess.TimeoutExpired:
                os.killpg(proc.pid,signal.SIGKILL)
                proc.wait()
                code = 124
        state['executed'] += 1
        data = raw.read_bytes()
        run = re.findall(rb'(?m)^\[ RUN      \] ([^\r\n]+)',data)
        ok = re.findall(rb'(?m)^\[       OK \] ([^\r\n]+) \([0-9]+ ms\)\r?$',data)
        good = code == 0 and run == ok == [test.encode()] and data.count(b'[  PASSED  ] 1 test.') == 1 and b'[  SKIPPED ]' not in data and b'[  FAILED  ]' not in data
        result = dict(row=row,identity=case['identity'],test=test,binary=case['binary'],exit=code,verdict='PASS' if good else 'ABNORMAL' if code==124 or code<0 else 'RED',log_sha256=sha(raw),wall_seconds=elapsed(timing) if code!=124 else None)
        rows.append(result)
        if row in prior_hashes:
            oldrow = prior_hashes[row][0]
            prior = (old / 'raw' / (oldrow+'.log')).read_bytes()
            result['comparator_row'] = oldrow
            result['equality'] = 'exact' if data==prior else 'N1/N2' if normalize(data)==normalize(prior) else 'different'
            state['inherited_equal'] += int(result['equality']!='different')
            valid = result['equality']!='different'
        else:
            require(expected[row][0]==test,'receipt identity mismatch')
            lines = data.replace(b'\r\n',b'\n').splitlines(keepends=True)
            receipts = [l for l in lines if l.startswith(b'RegionSquareMapScaling ')]
            for i, receipt in enumerate(receipts):
                (out / 'receipts' / (row+'-'+str(i)+'.txt')).write_bytes(receipt)
            base = template.replace(b'RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift',test.encode()).replace(b'RegionQuadSeparation',b'RegionSquareMapScaling')
            valid = len(lines)==13 and len(receipts)==1 and lines[6]==receipts[0] and re.fullmatch(receipt_pattern,receipts[0].rstrip(b'\n')) is not None and normalize(b''.join(lines[:6]+lines[7:]))==base
            result['log_shape_equal'] = valid
            result['receipt_equal'] = len(receipts)==1 and receipts[0]==expected[row][1]+b'\n'
            state['receipt_equal'] += int(result['receipt_equal'])
            state['receipt_mismatch'] += int(not result['receipt_equal'])
        print(json.dumps(result),flush=True)
        require(good and valid,'STOP row '+row)
        state['passed'] += 1
    require(state['passed']==13 and state['inherited_equal']==7,'slice count mismatch')
    status = 0
except Exception as e:
    state['error'] = str(e)
    print('STOP',str(e),flush=True)
finally:
    if all(n in globals() for n in ('before_pkg','before_old','before_view','before_source')):
        state['postflight'] = inventory(pkg)==before_pkg and inventory(old)==before_old and inventory(view)==before_view and inventory(extracted)==before_source
    if not state['postflight']:
        status=1
    state['unexecuted'] = [r['row'] for r in cases if r['row'] not in {v['row'] for v in rows}] if 'cases' in globals() else list(map(str,range(1,14)))
    (out/'ledger.json').write_text(json.dumps(rows,indent=2)+'\n')
    (out/'execution-boundary.json').write_text(json.dumps(state,indent=2)+'\n')
    (out/'SHA256SUMS').write_text(''.join(h+'  '+p+'\n' for p,h in sorted(inventory(out).items())))
    print(json.dumps(state),flush=True)
raise SystemExit(status)
PY
