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
source_sha = '775cb10c32955815449282e84a1fc28ece5d90ac'
workspace = Path(os.environ['GITHUB_WORKSPACE'])
gates = workspace / '.agents/Directional/gates'
state = dict(artifact=15891611730, source=source_sha, comparator=15872548102,
             planned=23, executed=0, passed=0,
             exact_equal=0, normalized_equal=0, template_equal=0, receipt_valid=0,
             cost_model_misses=[],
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

# D7 bounds, indexed by region. Q,T,min liftPairs,map limbs, min area,
# location bounds, box-test bounds, min lift, min certificate.
bounds = [
    (1052,194,1183,13,24,5432,17143392,5133017288,822560,62196400,177450,315200),
    (1052,200,1183,8,14,5600,17673600,2043194400,848000,38232000,177450,315200),
    (66,84,130,4,6,2352,465696,14098392,24864,498624,19500,10240),
    (1052,188,1182,11,20,5264,16613184,3581921136,797120,50502816,177300,315200),
    (66,84,130,2,2,2352,465696,3808728,24864,205632,19500,10240),
    (1052,194,1183,14,26,5432,17143392,5939573064,822560,67255920,177450,315200),
    (1052,194,1182,13,24,5432,17143392,5133017288,822560,62196400,177300,315200),
    (1052,198,1183,8,14,5544,17496864,2022762456,839520,37849680,177450,315200),
]
fields = ('region quadVertices triangles pairs boxedPairs liftPairs mapLimbs discLimbs '
          'sourceLimbs area location lift certificate total boxTests boxedLocation').split()
receipt_pattern = rb'SphereRegionSupportCharge ' + b' '.join(
    k.encode() + rb'=([0-9]+)' for k in fields)

def receipt_valid(line, region):
    m = re.fullmatch(receipt_pattern, line)
    if m is None:
        return False
    v = dict(zip(fields, map(int, m.groups())))
    q,t,l,mlo,mhi,a,llo,lhi,blo,bhi,lift,cert = bounds[region]
    return (v['region']==region and v['quadVertices']==q and v['triangles']==t
            and v['pairs']==q*t and v['discLimbs']==2
            and l<=v['liftPairs']<=v['boxedPairs']<=v['pairs']
            and mlo<=v['mapLimbs']<=mhi and v['area']>=a
            and llo<=v['location']<=lhi and blo<=v['boxTests']<=bhi
            and v['lift']>=lift and v['certificate']>=cert
            and v['boxedLocation']<=v['location']
            and v['total']==sum(v[k] for k in ('area','location','lift','certificate')))

status = 1
before = {}
try:
    require(os.environ['GITHUB_REPOSITORY']=='akashskypatel/Directional','repository mismatch')
    manifest=gates/'Architecture_M6_CP3_CB265_TB224_Region_Support_Charge_Census_Slice_Case_Manifest.tsv'
    exact=gates/'Architecture_M6_CP3_CB265_TB224_Region_Support_Charge_Census_Exact_Manifest.md'
    definition=workspace/'.agents/Directional/Architecture_M6_CP3_DEFN_P13_Region_Support_Bit_Cost_Admission_20261204.md'
    diff=workspace/'.agents/Directional/Architecture_M6_CP3_CB265_P13_Region_Support_Charge_Census_Exact.diff'
    prior_manifest=gates/'Architecture_M6_CP3_CB264_TB223_Region_Map_Bit_Cost_Admission_Slice_Case_Manifest.tsv'
    frozen={manifest:'115f0b8d9a5e94342955447b30aa032ceaf0643ff9fc63e18975a5036f1166c7',
            exact:'72ec199e68bc295afa8754123d45125626e8195ce8cc9225d80fc5dc41fec843',
            definition:'e9fbb72f7281ecc3d436fd71a17deac86f3033542fdb639e50d6a3c60bd39f1f',
            diff:'19a536de244cbd20f2dcf7b106994dcfde7685c33ada589bb483917b038874dc',
            prior_manifest:'9463082e7bd0563e9b69d9ea1342221d0b1446e0d6fbf5d27539658bba2b1b87'}
    for p,digest in frozen.items():
        verify(p,digest)
    cases,prior_cases=tsv(manifest),tsv(prior_manifest)
    require(len(cases)==23 and len({r['test'] for r in cases})==23 and len({r['identity'] for r in cases})==23,'case inventory mismatch')
    require([int(r['row']) for r in cases]==list(range(1,24)) and len(prior_cases)==15,'row inventory mismatch')
    require(cases[:15]==prior_cases and manifest.read_bytes().startswith(prior_manifest.read_bytes()),'inherited TSV mismatch')
    for c in cases:
        require((c['kind'],c['expect'],c['asserted_site'],c['binary'])==('GUARD','PASS','-','directional_compiled_api_tests'),'unexpected registration')
    expected={}
    for line in exact.read_text().splitlines():
        m=re.fullmatch(r'\| (\d+) \| `([^`]+)` \| (.*?) \| (?:`([0-9a-f]{64})`|—) \| `([0-9a-f]{64})` \|',line)
        if m:
            row,test,relation,rawhash,normhash=m.groups()
            expected[row]=(test,rawhash,normhash)
    require(set(expected)=={str(i) for i in range(1,24)},'manifest log inventory mismatch')
    pkg,prior=root/'package',root/'comparator-tb223'
    download(15891611730,'cdd225a46d18d0b5f711ff50cb1725c2f415b21e2d6fd4279589afcd999c4ef6',pkg)
    download(15872548102,'28a1f3358317c7faa35e9c178c52c706b8846c6ef18ed050a56a0ef6992ff488',prior)
    before[pkg]=package(pkg,'c1ff4cd2a6751f697f22bce78da012591ae3e6876d7164b011f3c1e5b093dcd4',28)
    before[prior]=package(prior,None,39)
    meta=pkg/'metadata'
    require((meta/'source-commit.txt').read_text().strip()==source_sha,'source mismatch')
    require(all((meta/n).read_text().strip()=='0' for n in ('build-exit-code.txt','preflight-exit-code.txt')),'compile/preflight failed')
    require(len(list(meta.glob('source-status-*.txt')))==5 and all(p.stat().st_size==0 for p in meta.glob('source-status-*.txt')),'dirty source')
    require({'runtimeExecution=false','exactArithmeticBackend=GMP'}<=set((meta/'command-boundary.txt').read_text().splitlines()),'compile boundary mismatch')
    archive=pkg/'source'/('source-'+source_sha+'.tar.gz')
    verify(archive,'f4da74a8de04665493fbc7ec511ba73d69f0d0115851d753d6dbc2a541f43354')
    extracted=root/'source'
    with tarfile.open(archive) as f:
        require(f.pax_headers.get('comment')==source_sha,'archive commit mismatch')
        f.extractall(extracted,filter='data')
    for base in (extracted,workspace):
        p=base/'tests/SurfaceCellTracingDisplayTests.cpp'
        verify(p,'dda21bc1fcfae1e4f433716e0c697df05600dfa9bd7b81b43060b068e5d4126e')
        require(subprocess.check_output(['git','hash-object','--no-filters',str(p)],text=True).strip()=='a021aed5fe5ae087515cbd857c5063c87e4609d5','post blob mismatch')
    for p,digest in frozen.items():
        verify(extracted/p.relative_to(workspace),digest)
    view=root/'view'
    shutil.copytree(pkg/'bin',view/'bin',copy_function=shutil.copy2)
    shutil.copytree(extracted/'benchmarks/fixtures',view/'test-data/benchmarks/fixtures')
    before[view],before[extracted]=inventory(view),inventory(extracted)
    modes={p:{str(f.relative_to(p)):f.stat().st_mode for f in p.rglob('*') if f.is_file()} for p in before}
    require(len(list((pkg/'bin').iterdir()))==6 and all(os.access(p,os.X_OK) for p in (pkg/'bin').iterdir()),'missing executable mode')
    binary=view/'bin/directional_compiled_api_tests'
    require(os.access(binary,os.X_OK),'missing view executable mode')
    deps=subprocess.check_output(['ldd',str(binary)],text=True)
    require('not found' not in deps and 'libgmp.so' in deps and 'libgmpxx.so' in deps,'GMP dependency mismatch')
    (out/'dependencies.txt').write_text(deps)
    prior_state=json.loads((prior/'execution-boundary.json').read_text())
    require(prior_state['passed']==15 and prior_state['postflight'] and prior_state['preflight'] and not prior_state['unexecuted'],'TB223 comparator not complete')
    prior_ledger={str(r['row']):r for r in json.loads((prior/'ledger.json').read_text())}
    require(len(prior_ledger)==15,'comparator ledger inventory mismatch')
    predictions={}
    for c in cases:
        row,test=c['row'],c['test']; n=int(row)
        pinned,rawhash,normhash=expected[row]
        require(pinned==test,'manifest test mismatch')
        if n<=15:
            prev=prior_ledger[row]
            require(prev['verdict']=='PASS' and prev['exit']==0 and prev['predicted_log_equal'],'comparator not PASS')
            require(all(prev[k]==c[k] for k in ('identity','test','binary')),'TB223 identity mismatch')
            p=prior/'raw'/(row+'.log'); verify(p,rawhash)
            require(prev['log_sha256']==rawhash and prev['normalized_sha256']==normhash,'comparator ledger hash mismatch')
            prediction=p.read_bytes()
        else:
            suite,old=prior_cases[14]['test'].split('.')
            new_suite,new=test.split('.')
            prediction=predictions['15'].replace(prior_cases[14]['test'].encode(),test.encode()).replace(suite.encode(),new_suite.encode())
            require(len(prediction.splitlines())==346,'template length mismatch')
        require(hashlib.sha256(normalize(prediction)).hexdigest()==normhash,'predicted log pin mismatch: '+row)
        predictions[row]=prediction
    state['preflight']=True
    for c in cases:
        row,test=c['row'],c['test']; n=int(row)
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
        normal=normalize(data)
        result=dict(row=row,identity=c['identity'],test=test,binary=c['binary'],exit=code,verdict='PASS' if good else 'ABNORMAL' if code==124 or code<0 else 'RED',log_sha256=sha(raw),normalized_sha256=hashlib.sha256(normal).hexdigest(),wall_seconds=elapsed(timing) if code!=124 else None)
        if n<=15:
            valid=normal==normalize(predictions[row]) and result['normalized_sha256']==expected[row][2]
            result['equality']='exact' if data==predictions[row] else 'N1/N2' if valid else 'different'
            state['exact_equal']+=int(valid and result['equality']=='exact')
            state['normalized_equal']+=int(valid and result['equality']=='N1/N2')
        else:
            lines=normal.splitlines(keepends=True)
            receipts=[i for i,l in enumerate(lines) if l.startswith(b'SphereRegionSupportCharge ')]
            receipt=lines[340] if len(lines)>340 else b''
            (out/'receipts'/(row+'.txt')).write_bytes(receipt)
            result['receipt_valid']=receipts==[340] and receipt_valid(receipt.rstrip(b'\n'),n-16)
            template=b''.join(lines[:340]+lines[341:])
            result['template_sha256']=hashlib.sha256(template).hexdigest()
            template_equal=len(lines)==347 and template==normalize(predictions[row]) and result['template_sha256']==expected[row][2]
            result['equality']='template' if template_equal else 'different'
            valid=template_equal and result['receipt_valid']
            state['template_equal']+=int(template_equal)
            state['receipt_valid']+=int(result['receipt_valid'])
            if result['wall_seconds'] is not None and result['wall_seconds']>60:
                state['cost_model_misses'].append(row)
        result['predicted_log_equal']=valid
        rows.append(result)
        print(json.dumps(result),flush=True)
        require(good and valid,'STOP row '+row)
        state['passed']+=1
    require(state['passed']==23 and state['exact_equal']+state['normalized_equal']==15 and state['template_equal']==state['receipt_valid']==8,'slice count mismatch')
    status=0
except Exception as e:
    state['error']=str(e)
    print('STOP',str(e),flush=True)
finally:
    if 'modes' in globals():
        state['postflight']=all(inventory(p)==v and {str(f.relative_to(p)):f.stat().st_mode for f in p.rglob('*') if f.is_file()}==modes[p] for p,v in before.items()) and all(sha(p)==digest for p,digest in frozen.items())
    if not state['postflight']:
        status=1
    state['unexecuted']=[r['row'] for r in cases if r['row'] not in {v['row'] for v in rows}] if 'cases' in globals() else list(map(str,range(1,24)))
    (out/'ledger.json').write_text(json.dumps(rows,indent=2)+'\n')
    (out/'execution-boundary.json').write_text(json.dumps(state,indent=2)+'\n')
    (out/'SHA256SUMS').write_text(''.join(h+'  '+p+'\n' for p,h in sorted(inventory(out).items())))
    print(json.dumps(state),flush=True)
raise SystemExit(status)
PY
