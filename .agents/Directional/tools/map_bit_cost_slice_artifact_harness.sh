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
source_sha = 'd9121a9f5dcdc8867827c7f007b9e2b6616f965f'
workspace = Path(os.environ['GITHUB_WORKSPACE'])
gates = workspace / '.agents/Directional/gates'
state = dict(artifact=15869922273, source=source_sha, comparator=15855043626,
             full_comparator=15834833236, planned=15, executed=0, passed=0,
             exact_equal=0, normalized_equal=0, charge_equal=0, refusal_equal=0,
             preflight=False, postflight=False, compile=False, configure=False,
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
    if digest is not None:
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
before = {}
try:
    require(os.environ['GITHUB_REPOSITORY'] == 'akashskypatel/Directional', 'repository mismatch')
    manifest = gates / 'Architecture_M6_CP3_CB264_TB223_Region_Map_Bit_Cost_Admission_Slice_Case_Manifest.tsv'
    exact = gates / 'Architecture_M6_CP3_CB264_TB223_Region_Map_Bit_Cost_Admission_Exact_Manifest.md'
    definition = workspace / '.agents/Directional/Architecture_M6_CP3_DEFN_P13_Region_Map_Bit_Cost_Admission_20261204.md'
    diff = workspace / '.agents/Directional/Architecture_M6_CP3_CB264_P13_Region_Map_Bit_Cost_Admission_Exact.diff'
    prior_manifest = gates / 'Architecture_M6_CP3_CB263_TB222_Region_Map_Scaling_Census_Slice_Case_Manifest.tsv'
    full_manifest = gates / 'Architecture_M6_CP3_CB262B_TB221_Region_Pair_Intersection_Full_Gate_Case_Manifest.tsv'
    frozen = {manifest:'9463082e7bd0563e9b69d9ea1342221d0b1446e0d6fbf5d27539658bba2b1b87', exact:'699d23127b1e942f0f0a5aac5ec697117fb21ab893c667cd9066f673603b4d25', definition:'c02df99d3a1e18440a1bd10effe6bab2d372f88e3554b14e9f015c148aa91c8d', diff:'3372016327993e5fce8e06bb0258009a01f7befed3086d9c7deb56136f61f221', prior_manifest:'54a050789aed4d1dea71a81ac3ce1342ce42fc63812408d92e2dfec36fe7d365', full_manifest:'080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296'}
    for p,digest in frozen.items():
        verify(p,digest)
    cases, prior_cases, full_cases = tsv(manifest), tsv(prior_manifest), tsv(full_manifest)
    require(len(cases)==15 and len({r['test'] for r in cases})==15 and len({r['identity'] for r in cases})==15, 'case inventory mismatch')
    require([int(r['row']) for r in cases]==list(range(1,16)) and len(prior_cases)==13 and len(full_cases)==1134, 'row inventory mismatch')
    require(cases[:13]==prior_cases and manifest.read_bytes().startswith(prior_manifest.read_bytes()), 'inherited TSV mismatch')
    require(not {r['test'] for r in cases[13:]} & {r['test'] for r in prior_cases+full_cases}, 'new registration mismatch')
    for case in cases:
        require((case['kind'],case['expect'],case['asserted_site'],case['binary'])==('GUARD','PASS','-','directional_compiled_api_tests'), 'unexpected registration')
    expected = {}
    for line in exact.read_text().splitlines():
        m=re.fullmatch(r'\| (\d+) \| `([^`]+)` \| (.*?) \| (?:`([0-9a-f]{64})`|—) \| `([0-9a-f]{64})` \|',line)
        if m:
            row,test,relation,rawhash,normhash=m.groups()
            expected[row]=(test,relation,rawhash,normhash)
    require(set(expected)=={str(i) for i in range(1,16)},'manifest log inventory mismatch')
    receipts=[l.encode() for l in exact.read_text().splitlines() if l.startswith('RegionSquareMapScaling order=')]
    require(len(receipts)==6,'manifest receipt inventory mismatch')
    pkg,prior,full=root/'package',root/'comparator-tb222',root/'comparator-tb221'
    download(15869922273,'a232805910c7426828164c080ca5e12c2faac958e270ec9ef0866174d7e46a54',pkg)
    download(15855043626,'0874e97921b1d641a8246a5cf409a31d57d29927c1fb18ae8e479b3730e47a63',prior)
    download(15834833236,'3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca',full)
    for p,digest,count in [(pkg,'ab0fd966b835ca66850a1496fe4433e821e57fd4136857a631799a44a408b197',28),(prior,None,35),(full,'52ef338c7cca62c45716991b59fe4f91fc26150931343ae8e945cb6735be7dae',2276)]:
        before[p]=package(p,digest,count)
    meta=pkg/'metadata'
    require((meta/'source-commit.txt').read_text().strip()==source_sha,'source mismatch')
    require(all((meta/n).read_text().strip()=='0' for n in ('build-exit-code.txt','preflight-exit-code.txt')),'compile/preflight failed')
    require(len(list(meta.glob('source-status-*.txt')))==5 and all(p.stat().st_size==0 for p in meta.glob('source-status-*.txt')),'dirty source')
    require({'runtimeExecution=false','exactArithmeticBackend=GMP'} <= set((meta/'command-boundary.txt').read_text().splitlines()),'compile boundary mismatch')
    archive=pkg/'source'/('source-'+source_sha+'.tar.gz')
    verify(archive,'6757258aa2b59eae0267b7e5fca5c24004d028df779663ee314a86abf8023552')
    extracted=root/'source'
    with tarfile.open(archive) as f:
        require(f.pax_headers.get('comment')==source_sha,'archive commit mismatch')
        f.extractall(extracted,filter='data')
    blobs={'include/directional/geometry/RegionSquareMap.h':('fd5cc90f5a6212a432cf5088a1d5e5959c948a04','312fc8146cc83ebb62143d33992cd2670c234ee05873f1c0e534e7135d97d21b'), 'src/geometry/RegionSquareMap.cpp':('63a40ff1b208187630ed821db93eee90f38c7aba','cf880193c2cf85c923b508a8bef0a859f7d98bd76340b064b84fb10358032b6f'), 'tests/SurfaceCellTracingDisplayTests.cpp':('2f2c46f5ba54acf072b63ce8b85bd7b353ebca4a','a9ea0f0a89c24eb567e4e258a8c0cdc51c3df532809f8e39f9a3c0829739cfc3')}
    for base in (extracted,workspace):
        for rel,(blob,digest) in blobs.items():
            verify(base/rel,digest)
            require(subprocess.check_output(['git','hash-object','--no-filters',str(base/rel)],text=True).strip()==blob,'post blob mismatch: '+rel)
    for p,digest in frozen.items():
        verify(extracted/p.relative_to(workspace),digest)
    view=root/'view'
    shutil.copytree(pkg/'bin',view/'bin',copy_function=shutil.copy2)
    shutil.copytree(extracted/'benchmarks/fixtures',view/'test-data/benchmarks/fixtures')
    before[view],before[extracted]=inventory(view),inventory(extracted)
    modes={p:{str(f.relative_to(p)):f.stat().st_mode for f in p.rglob('*') if f.is_file()} for p in before}
    binary=view/'bin/directional_compiled_api_tests'
    require(os.access(binary,os.X_OK) and os.access(pkg/'bin'/binary.name,os.X_OK),'missing executable mode')
    deps=subprocess.check_output(['ldd',str(binary)],text=True)
    require('not found' not in deps and 'libgmp.so' in deps and 'libgmpxx.so' in deps,'GMP dependency mismatch')
    (out/'dependencies.txt').write_text(deps)
    prior_state=json.loads((prior/'execution-boundary.json').read_text())
    require(prior_state['passed']==13 and prior_state['postflight'] and prior_state['preflight'] and prior_state['receipt_equal']==6,'TB222 comparator not complete')
    prior_ledger={str(r['row']):r for r in json.loads((prior/'ledger.json').read_text())}
    full_ledger={r['row']:r for r in tsv(full/'ledger.tsv')}
    require(len(prior_ledger)==13 and len(full_ledger)==1134,'comparator ledger inventory mismatch')
    for ledger in (prior_ledger,full_ledger):
        require(all(r['verdict']=='PASS' and str(r['exit'])=='0' for r in ledger.values()),'comparator not PASS')
    for case in prior_cases:
        row=case['row']; prev=prior_ledger[row]
        require(all(prev[k]==case[k] for k in ('identity','test','binary')),'TB222 identity mismatch')
        verify(prior/'raw'/(row+'.log'),prev['log_sha256'])
    full_case=full_cases[1041]; prev=full_ledger['1042']
    require(full_case['row']=='1042' and all(prev[k]==full_case[k] for k in ('identity','test','binary')),'TB221 row 1042 identity mismatch')
    verify(full/'raw/1042.log',prev['log_sha256'])
    # Derive the predicted complete logs independently from the immutable comparators.
    predictions={}
    for case in cases:
        row,test=case['row'],case['test']; n=int(row)
        pinned_test,relation,rawhash,normhash=expected[row]
        require(test==pinned_test,'manifest test mismatch')
        if n<=13:
            raw=(prior/'raw'/(row+'.log')).read_bytes()
            if n<=7:
                require(hashlib.sha256(raw).hexdigest()==rawhash,'prior raw pin mismatch: '+row)
                prediction=raw
            else:
                m=re.search(r'work=(\d+) -> work=(\d+)',relation)
                require(m is not None,'work change not pinned')
                a,b=(('work='+v).encode() for v in m.groups())
                require(raw.count(a)==1,'prior charge occurrence mismatch')
                prediction=raw.replace(a,b,1)
                found=[l for l in normalize(prediction).splitlines() if l.startswith(b'RegionSquareMapScaling ')]
                require(found==[receipts[n-8]],'predicted receipt mismatch: '+row)
        elif n==14:
            raw=(prior/'raw/8.log').read_bytes()
            lines=raw.splitlines(keepends=True)
            found=[l for l in lines if l.startswith(b'RegionSquareMapScaling ')]
            require(len(found)==1,'prior row 8 receipt mismatch')
            prediction=b''.join(l for l in lines if l!=found[0]).replace(prior_cases[7]['test'].encode(),test.encode())
            require(len(prediction.splitlines())==12,'row 14 prediction length mismatch')
        else:
            raw=(full/'raw/1042.log').read_bytes()
            prediction=raw.replace(full_case['test'].encode(),test.encode())
            require(len(prediction.splitlines())==346,'row 15 prediction length mismatch')
        require(hashlib.sha256(normalize(prediction)).hexdigest()==normhash,'predicted log pin mismatch: '+row)
        predictions[row]=prediction
    state['preflight']=True
    for case in cases:
        row,test=case['row'],case['test']; n=int(row)
        work=root/'run'/row; work.mkdir(parents=True)
        raw,timing=out/'raw'/(row+'.log'),out/'resources'/(row+'.time.txt')
        cmd=['/usr/bin/time','-v','-o',str(timing),'env','GTEST_FAIL_IF_NO_TEST_SELECTED=1','GTEST_COLOR=no',str(binary),'--gtest_filter='+test]
        with raw.open('wb') as f:
            proc=subprocess.Popen(cmd,cwd=work,stdout=f,stderr=subprocess.STDOUT,start_new_session=True)
            try:
                code=proc.wait(timeout=600)
            except subprocess.TimeoutExpired:
                os.killpg(proc.pid,signal.SIGKILL); proc.wait(); code=124
        state['executed']+=1
        data=raw.read_bytes()
        run=re.findall(rb'(?m)^\[ RUN      \] ([^\r\n]+)',data)
        ok=re.findall(rb'(?m)^\[       OK \] ([^\r\n]+) \([0-9]+ ms\)\r?$',data)
        good=code==0 and run==ok==[test.encode()] and data.count(b'[  PASSED  ] 1 test.')==1 and b'[  SKIPPED ]' not in data and b'[  FAILED  ]' not in data
        valid=(data==predictions[row] if n<=5 else normalize(data)==normalize(predictions[row]))
        result=dict(row=row,identity=case['identity'],test=test,binary=case['binary'],exit=code,verdict='PASS' if good else 'ABNORMAL' if code==124 or code<0 else 'RED',log_sha256=sha(raw),normalized_sha256=hashlib.sha256(normalize(data)).hexdigest(),wall_seconds=elapsed(timing) if code!=124 else None,equality=('exact' if data==predictions[row] else 'N1/N2' if valid else 'different'),predicted_log_equal=valid)
        if 8<=n<=13:
            found=[l for l in data.splitlines(keepends=True) if l.startswith(b'RegionSquareMapScaling ')]
            for i,receipt in enumerate(found):
                (out/'receipts'/(row+'-'+str(i)+'.txt')).write_bytes(receipt)
            result['receipt_equal']=found==[receipts[n-8]+b'\n']
            valid=valid and result['receipt_equal']
            state['charge_equal']+=int(valid)
        elif n<=5:
            state['exact_equal']+=int(valid)
        elif n==14:
            state['refusal_equal']+=int(good and valid)
        else:
            state['normalized_equal']+=int(valid)
        rows.append(result)
        print(json.dumps(result),flush=True)
        require(good and valid and result['normalized_sha256']==expected[row][3],'STOP row '+row)
        state['passed']+=1
    require((state['passed'],state['exact_equal'],state['normalized_equal'],state['charge_equal'],state['refusal_equal'])==(15,5,3,6,1),'slice count mismatch')
    status=0
except Exception as e:
    state['error']=str(e)
    print('STOP',str(e),flush=True)
finally:
    if 'modes' in globals():
        state['postflight']=all(inventory(p)==v and {str(f.relative_to(p)):f.stat().st_mode for f in p.rglob('*') if f.is_file()}==modes[p] for p,v in before.items()) and all(sha(p)==digest for p,digest in frozen.items())
    if not state['postflight']:
        status=1
    state['unexecuted']=[r['row'] for r in cases if r['row'] not in {v['row'] for v in rows}] if 'cases' in globals() else list(map(str,range(1,16)))
    (out/'ledger.json').write_text(json.dumps(rows,indent=2)+'\n')
    (out/'execution-boundary.json').write_text(json.dumps(state,indent=2)+'\n')
    (out/'SHA256SUMS').write_text(''.join(h+'  '+p+'\n' for p,h in sorted(inventory(out).items())))
    print(json.dumps(state),flush=True)
raise SystemExit(status)
PY
