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
for p in (root, out / 'raw', out / 'resources', out / 'predictions'):
    p.mkdir(parents=True, exist_ok=True)
source_sha = '0b8d2fe6639bf9dcf82a1a7fb16645f0bc1dbc5c'
workspace = Path(os.environ['GITHUB_WORKSPACE'])
gates = workspace / '.agents/Directional/gates'
state = dict(artifact=15915406645, source=source_sha, comparator=15911850124, prospective_comparator=15834833236,
             planned=32, executed=0, passed=0,
             exact_equal=0, normalized_equal=0, template_equal=0,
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
    reply = subprocess.run(curl + [api], capture_output=True)
    require(reply.returncode==0,'artifact metadata request failed')
    details = json.loads(reply.stdout)
    require(details['id'] == i and details['digest'] == 'sha256:' + digest and not details['expired'], 'artifact identity mismatch')
    z = root / (dest.name + '.zip')
    require(subprocess.run(curl + [api + '/zip', '-o', str(z)]).returncode==0,'artifact download failed')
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
    require(os.environ['GITHUB_REPOSITORY']=='akashskypatel/Directional','repository mismatch')
    manifest=gates/'Architecture_M6_CP3_CB268_TB227_Region_Support_Charge_Slice_Case_Manifest.tsv'
    exact=gates/'Architecture_M6_CP3_CB268_TB227_Region_Support_Charge_Exact_Manifest.md'
    definition=workspace/'.agents/Directional/Architecture_M6_CP3_DEFN_P13_Region_Support_Charge_20261205.md'
    diff=workspace/'.agents/Directional/Architecture_M6_CP3_CB268_P13_Region_Support_Charge_Exact.diff'
    prior_manifest=gates/'Architecture_M6_CP3_CB267_TB226_Region_Support_Box_Storage_Slice_Case_Manifest.tsv'
    build=workspace/'.agents/Directional/Architecture_M6_CP3_CB268_P13_Region_Support_Charge_Code_Build_Record_20261205.md'
    verify(build,'c158347f0f8d427e74ef0d8104846ffb31db453562e61affea58ce325dcedd3b')
    frozen={manifest:'90b5c685725a5b45c8803a820baa22fb54ae3bd83806e38dce8542e70053d39e',
            exact:'b714fb0a6f598fad72c1fe8e2f5d7c4b0184beed870d45b5c6c953dca3546d81',
            definition:'726b04ce243268ac27f108957273712aef9919c72c9d6425f5572d1787187865',
            diff:'a5d7a41ccb965ec376f38857035829e067f0b317509ce0b4fd16c61831320bae',
            prior_manifest:'3b9218543523e02d65b0af3f68ba6d80a3fac075fa1f6360199721730f9afea6'}
    for p,digest in frozen.items():
        verify(p,digest)
    cases,prior_cases=tsv(manifest),tsv(prior_manifest)
    require(len(cases)==32 and len({r['test'] for r in cases})==32 and len({r['identity'] for r in cases})==32,'case inventory mismatch')
    require([int(r['row']) for r in cases]==list(range(1,33)) and len(prior_cases)==26,'row inventory mismatch')
    require(cases[:26]==prior_cases and manifest.read_bytes().startswith(prior_manifest.read_bytes()),'inherited TSV mismatch')
    for c in cases:
        require((c['kind'],c['expect'],c['asserted_site'],c['binary'])==('GUARD','PASS','-','directional_compiled_api_tests'),'unexpected registration')
    expected={}
    for line in exact.read_text().splitlines():
        m=re.fullmatch(r'\| (\d+) \| `([^`]+)` \| (.*?) \| (?:`([0-9a-f]{64})`|—) \| `([0-9a-f]{64})` \|',line)
        if m:
            row,test,relation,rawhash,normhash=m.groups()
            expected[row]=(test,rawhash,normhash)
    require(set(expected)=={str(i) for i in range(1,33)},'manifest log inventory mismatch')
    pkg,prior,prospective=root/'package',root/'comparator-tb226',root/'comparator-tb221'
    download(15915406645,'3d19edf216807bfecf46ebbacf1b3e7a3371c6436d5213b0b145c5f31e575711',pkg)
    download(15911850124,'144fab045885426d5a81e7eb0c6c67b11423c76cbe1d05bbed76073ba54decc6',prior)
    download(15834833236,'3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca',prospective)
    before[pkg]=package(pkg,'68e8e10d479bb54d3d6013004185c14e46119b9cb69a5c73c8f362737d8ea81f',28)
    before[prior]=package(prior,None,81)
    before[prospective]=package(prospective,None,2276)
    meta=pkg/'metadata'
    require((meta/'source-commit.txt').read_text().strip()==source_sha,'source mismatch')
    require(all((meta/n).read_text().strip()=='0' for n in ('build-exit-code.txt','preflight-exit-code.txt')),'compile/preflight failed')
    require(len(list(meta.glob('source-status-*.txt')))==5 and all(p.stat().st_size==0 for p in meta.glob('source-status-*.txt')),'dirty source')
    require({'runtimeExecution=false','exactArithmeticBackend=GMP'}<=set((meta/'command-boundary.txt').read_text().splitlines()),'compile boundary mismatch')
    require('libgmpxx.so' in (meta/'gmp-evidence.txt').read_text() and 'libgmp.so' in (meta/'gmp-evidence.txt').read_text(),'GMP link mismatch')
    require(len((meta/'compiled-targets.txt').read_text().splitlines())==8,'target count mismatch')
    archive=pkg/'source'/('source-'+source_sha+'.tar.gz')
    verify(archive,'8bf07b84b7400fd90682bd54b2c8327f9d9e32025f592bf2be48d2eda894a04f')
    extracted=root/'source'
    with tarfile.open(archive) as f:
        require(f.pax_headers.get('comment')==source_sha,'archive commit mismatch')
        f.extractall(extracted,filter='data')
    post={
        'include/directional/geometry/RegionQuadSupport.h':('d2292bcb1c05b072e987c39dcdda00b735bf030677ffac100a85b93931173c8f','419f0a227872ba4e2407c08c728ef13e91a28253'),
        'src/geometry/RegionQuadSupport.cpp':('ef3555847e14c927e719019e9f2d65f4ac97a3adc2c5c3a0180a9e16e0548ae9','dc8fbd6e783a27b03cf14fcac3de1cff27f71f0c'),
        'tests/SurfaceCellTracingDisplayTests.cpp':('dddb0b9f1d2224ca4e8fb518be4b775cb9f91cee933aae593e386684c4dc4e24','605b6dd5ac22da049925df52bd77a50237e8ae2a')}
    for base in (extracted,workspace):
        for path,(digest,blob) in post.items():
            p=base/path
            verify(p,digest)
            require(subprocess.check_output(['git','hash-object','--no-filters',str(p)],text=True).strip()==blob,'post blob mismatch: '+path)
    for p,digest in frozen.items():
        verify(extracted/p.relative_to(workspace),
               {exact:'ac6e9492d2e2fe8953e2fd602ebf822601fb06bcfee693731db4ca25e3ecb4cd',
                definition:'cd6a7997a75cdb375a0d3e078d4b92181a528fae2c1440a11db16fef3db098b0'}.get(p,digest))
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
    require(prior_state['planned']==prior_state['executed']==prior_state['passed']==26 and prior_state['postflight'] and prior_state['preflight'] and not prior_state['unexecuted'],'TB226 comparator not complete')
    prior_ledger={str(r['row']):r for r in json.loads((prior/'ledger.json').read_text())}
    require(len(prior_ledger)==26,'comparator ledger inventory mismatch')
    prospective_state=json.loads((prospective/'execution-boundary.json').read_text())
    require(prospective_state['exit']==0 and prospective_state['state']['postflight'] and
            prospective_state['state']['planned']==prospective_state['state']['executed']==prospective_state['state']['passed']==1134,
            'TB221 comparator not complete')
    prospective_ledger={r['row']:r for r in tsv(prospective/'ledger.tsv')}
    require(len(prospective_ledger)==1134,'TB221 ledger inventory mismatch')
    predictions={}
    for c in cases:
        row,test=c['row'],c['test']; n=int(row)
        pinned,rawhash,normhash=expected[row]
        require(pinned==test,'manifest test mismatch')
        if n<=26:
            prev=prior_ledger[row]
            require(prev['verdict']=='PASS' and prev['exit']==0 and prev['predicted_log_equal'],'comparator not PASS')
            require(all(prev[k]==c[k] for k in ('identity','test','binary')),'TB226 identity mismatch')
            p=prior/'raw'/(row+'.log'); verify(p,rawhash)
            require(prev['log_sha256']==rawhash and prev['normalized_sha256']==normhash,'comparator ledger hash mismatch')
            prediction=p.read_bytes()
        elif n<=30:
            refrow={27:'1060',28:'1051',29:'1116',30:'1085'}[n]
            prev=prospective_ledger[refrow]
            require(prev['verdict']=='PASS' and prev['exit']=='0' and
                    prev['test']==test and prev['binary']==c['binary'] and
                    prev['run']==prev['passed']=='1' and prev['skipped']=='0',
                    'TB221 identity/verdict mismatch')
            p=prospective/'raw'/(refrow+'.log'); verify(p,rawhash)
            require(prev['log_sha256']==rawhash,'TB221 ledger hash mismatch')
            prediction=p.read_bytes()
        else:
            suite,old=prior_cases[14]['test'].split('.')
            new_suite,new=test.split('.')
            prediction=normalize(predictions['15']).replace(prior_cases[14]['test'].encode(),test.encode()).replace(suite.encode(),new_suite.encode())
            require(len(prediction.splitlines())==346,'template length mismatch')
        require(hashlib.sha256(normalize(prediction)).hexdigest()==normhash,'predicted log pin mismatch: '+row)
        predictions[row]=prediction
    for row,prediction in predictions.items():
        (out/'predictions'/(row+'.log')).write_bytes(normalize(prediction))
    state['preflight']=True
    print('PREFLIGHT 32/32 predictions verified',flush=True)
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
        result=dict(row=row,identity=c['identity'],test=test,binary=c['binary'],exit=code,verdict='PASS' if good else 'ABNORMAL' if code==124 or code<0 or code>=128 or not run else 'RED',log_sha256=sha(raw),normalized_sha256=hashlib.sha256(normal).hexdigest(),wall_seconds=elapsed(timing) if code!=124 else None)
        valid=normal==normalize(predictions[row]) and result['normalized_sha256']==expected[row][2]
        if n<=30:
            result['equality']='exact' if data==predictions[row] else 'N1/N2' if valid else 'different'
            state['exact_equal']+=int(valid and result['equality']=='exact')
            state['normalized_equal']+=int(valid and result['equality']=='N1/N2')
        else:
            result['equality']='template' if valid else 'different'
            state['template_equal']+=int(valid)
        result['predicted_log_equal']=valid
        rows.append(result)
        print(json.dumps(result),flush=True)
        require(good and valid,'STOP row '+row)
        state['passed']+=1
    require(state['passed']==32 and state['exact_equal']+state['normalized_equal']==30 and state['template_equal']==2,'slice count mismatch')
    status=0
except Exception as e:
    state['error']=str(e)
    print('STOP',str(e),flush=True)
finally:
    if 'modes' in globals():
        state['postflight']=all(inventory(p)==v and {str(f.relative_to(p)):f.stat().st_mode for f in p.rglob('*') if f.is_file()}==modes[p] for p,v in before.items()) and all(sha(p)==digest for p,digest in frozen.items()) and sha(build)=='c158347f0f8d427e74ef0d8104846ffb31db453562e61affea58ce325dcedd3b'
    if not state['postflight']:
        status=1
    state['unexecuted']=[r['row'] for r in cases if r['row'] not in {v['row'] for v in rows}] if 'cases' in globals() else list(map(str,range(1,33)))
    (out/'ledger.json').write_text(json.dumps(rows,indent=2)+'\n')
    (out/'execution-boundary.json').write_text(json.dumps(state,indent=2)+'\n')
    (out/'SHA256SUMS').write_text(''.join(h+'  '+p+'\n' for p,h in sorted(inventory(out).items())))
    print(json.dumps(state),flush=True)
raise SystemExit(status)
PY
