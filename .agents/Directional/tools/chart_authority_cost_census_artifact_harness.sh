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
source_sha = '33801598dea09b09822c2f49ffa7821fa4a2f84a'
workspace = Path(os.environ['GITHUB_WORKSPACE'])
gates = workspace / '.agents/Directional/gates'
state = dict(artifact=15968977621, source=source_sha, comparator=15963562544,
             planned=4, executed=0, passed=0,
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
    manifest=gates/'Architecture_M6_CP3_CB271_TB230_Chart_Authority_Cost_Census_Slice_Case_Manifest.tsv'
    exact=gates/'Architecture_M6_CP3_CB271_TB230_Chart_Authority_Cost_Census_Exact_Manifest.md'
    prior_manifest=gates/'Architecture_M6_CP3_CB270_TB229_Chain_Chart_Set_Slice_Case_Manifest.tsv'
    build=workspace/'.agents/Directional/Architecture_M6_CP3_CB271_P13_Chart_Authority_Cost_Census_Code_Build_Record_20261206.md'
    frozen={workspace/'.agents/Directional'/p: digest for p,digest in {'gates/Architecture_M6_CP3_CB271_TB230_Chart_Authority_Cost_Census_Slice_Case_Manifest.tsv': '43be25771de725643100e564c59decd2b1f10ec36487d4bad3b34535a93d69b8', 'gates/Architecture_M6_CP3_CB271_TB230_Chart_Authority_Cost_Census_Exact_Manifest.md': 'fdb7de46b09cc90352f597b47174a559638e2ce131f2ae4b2ca8bb17b307ffdc', 'Architecture_M6_CP3_DEFN_P13_Chart_Authority_Cost_Census_20261206.md': 'd886ace5206fb45e475db3e2744566efa67ed72797df256c46583c578b7fb89f', 'Architecture_M6_CP3_CB271_P13_Chart_Authority_Cost_Census_Exact.diff': '2f744707c0a40b610cf1f4dfa2910ba94d6a18db0b58f0f0658cc16e6c356b42', 'gates/Architecture_M6_CP3_CB270_TB229_Chain_Chart_Set_Slice_Case_Manifest.tsv': '598eed255157e21082b225c0e3c9b04dcd83d7da29f516b64cf3643356bd83dd'}.items()}
    build_digest='06367c0d3f0b20f0285c863687c177747facbe46bf1a87147da35ef9f70db560'
    verify(build,build_digest)
    for p,digest in frozen.items():
        verify(p,digest)
    cases,prior_cases=tsv(manifest),tsv(prior_manifest)
    require(len(cases)==4 and len({r['test'] for r in cases})==4 and len({r['identity'] for r in cases})==4,'case inventory mismatch')
    require([int(r['row']) for r in cases]==[1,2,3,4] and cases[:2]==prior_cases,'row inventory mismatch')
    for c in cases:
        require((c['kind'],c['expect'],c['asserted_site'],c['binary'])==('GUARD','PASS','-','directional_compiled_api_tests'),'unexpected registration')
    expected={}
    for line in exact.read_text().splitlines():
        m=re.fullmatch(r'\| (\d+) \| `([^`]+)` \| .*? \| `([0-9a-f]{64})` \|',line)
        if m:
            row,test,normhash=m.groups()
            expected[row]=(test,normhash)
    require(set(expected)=={'1','2','3','4'},'manifest log inventory mismatch')
    pkg,prior=root/'package',root/'comparator-tb229'
    download(15968977621,'2cbe49998c8cd1751d39eb72de47905dae78fefe6bb84e1ceaba255788dd5d0e',pkg)
    download(15963562544,'fd29345ead1ec41bd0bd9f1bf85fa5093398568450b484b96a075ab1b19c9789',prior)
    before[pkg]=package(pkg,'ae7c7118cf3539d446fdf2fc7e7e37d291cab6b35fddde226d6dbe9d2f3b27e8',23)
    before[prior]=package(prior,None,9)
    meta=pkg/'metadata'
    require((meta/'source-commit.txt').read_text().strip()==source_sha,'source mismatch')
    require(all((meta/n).read_text().strip()=='0' for n in ('build-exit-code.txt','preflight-exit-code.txt')),'compile/preflight failed')
    require(len(list(meta.glob('source-status-*.txt')))==5 and all(p.stat().st_size==0 for p in meta.glob('source-status-*.txt')),'dirty source')
    require({'runtimeExecution=false','exactArithmeticBackend=GMP'}<=set((meta/'command-boundary.txt').read_text().splitlines()),'compile boundary mismatch')
    require('libgmpxx.so' in (meta/'gmp-evidence.txt').read_text() and 'libgmp.so' in (meta/'gmp-evidence.txt').read_text(),'GMP link mismatch')
    require((meta/'compiled-targets.txt').read_text().splitlines()==['directional_compiled_api_tests'],'target mismatch')
    archive=pkg/'source'/('source-'+source_sha+'.tar.gz')
    verify(archive,'16b202e6d77662293a6d49e886260d2621b43a0ea8013673288a3b40b670e3d4')
    extracted=root/'source'
    with tarfile.open(archive) as f:
        require(f.pax_headers.get('comment')==source_sha,'archive commit mismatch')
        f.extractall(extracted,filter='data')
    for base in (extracted,workspace):
        for name,(blob,digest) in {'include/directional/geometry/SourceChartTransitions.h': ('3187966244d03dddb27334d23fffb31a53adac23', '7d46217115cf2fe736fc1079a094555701839b5826e31a87db2a096f65d287af'), 'include/directional/validation/SourceAuthoritativeMeshValidator.h': ('a4bd83c8caeeddade648c4a00d90e5208557dac0', '1250c3a651c35bea36e51bfe79f1ecf14bbf15c8f76af5888bc079bfee644d39'), 'src/validation/SourceAuthoritativeMeshValidator.cpp': ('80aa874129dd94845517322db182e2a91ca67262', '108791e15b4c06808f79bd2a3674d32f0166867a2dd395b00c714706e744da47'), 'tests/SurfaceCellTracingDisplayTests.cpp': ('a547dcab1fa896435512ea94cdbc513279e66206', 'fb886e2f75535c0c3087bc3fe9a559ff0d580ea29a2fb4d9da34a3ca1b72a141')}.items():
            p=base/name
            verify(p,digest)
            require(subprocess.check_output(['git','hash-object','--no-filters',str(p)],text=True).strip()==blob,'post blob mismatch: '+name)
    for p,digest in frozen.items():
        verify(extracted/p.relative_to(workspace),digest)
    for directory in ('src','include','tests','benchmarks','cmake'):
        require(inventory(extracted/directory)==inventory(workspace/directory),'source tree mismatch: '+directory)
    require(sha(extracted/'CMakeLists.txt')==sha(workspace/'CMakeLists.txt'),'CMake source mismatch')
    view=root/'view'
    shutil.copytree(pkg/'bin',view/'bin',copy_function=shutil.copy2)
    shutil.copytree(extracted/'benchmarks/fixtures',view/'test-data/benchmarks/fixtures')
    before[view],before[extracted]=inventory(view),inventory(extracted)
    modes={p:{str(f.relative_to(p)):f.stat().st_mode for f in p.rglob('*') if f.is_file()} for p in before}
    require(len(list((pkg/'bin').iterdir()))==1 and all(os.access(p,os.X_OK) for p in (pkg/'bin').iterdir()),'missing executable mode')
    binary=view/'bin/directional_compiled_api_tests'
    require(os.access(binary,os.X_OK),'missing view executable mode')
    deps=subprocess.check_output(['ldd',str(binary)],text=True)
    require('not found' not in deps and 'libgmp.so' in deps and 'libgmpxx.so' in deps,'GMP dependency mismatch')
    (out/'dependencies.txt').write_text(deps)
    prior_state=json.loads((prior/'execution-boundary.json').read_text())
    require(prior_state['planned']==prior_state['executed']==prior_state['passed']==2 and prior_state['postflight'] and prior_state['preflight'] and not prior_state['unexecuted'],'TB229 comparator not complete')
    prior_ledger={str(r['row']):r for r in json.loads((prior/'ledger.json').read_text())}
    require(len(prior_ledger)==2,'comparator ledger inventory mismatch')
    oldname=prior_cases[0]['test']
    oldsuite=oldname.split('.')[0]
    template=(prior/'raw/1.log').read_bytes()
    def template_prediction(name):
        suite=name.split('.')[0]
        data=template.replace(oldname.encode(),name.encode())
        data=re.sub(rb'(?m)^(\[----------\] 1 test from )'+oldsuite.encode()+rb'(?=\s*(?:\(|$))',lambda m:m.group(1)+suite.encode(),data)
        prediction=normalize(data)
        require(len(prediction.splitlines())==346,'template length mismatch')
        return prediction
    predictions={}
    for c in cases:
        row,test=c['row'],c['test']
        pinned,normhash=expected[row]
        require(pinned==test,'manifest test mismatch')
        prediction=template_prediction(test)
        require(hashlib.sha256(prediction).hexdigest()==normhash,'predicted log pin mismatch: '+row)
        if row in ('1','2'):
            prev=prior_ledger[row]; raw=prior/'raw'/(row+'.log')
            require(prev['verdict']=='PASS' and prev['exit']==0 and prev['predicted_log_equal'],'comparator not PASS')
            require(all(prev[k]==c[k] for k in ('identity','test','binary')),'TB229 identity mismatch')
            verify(raw,prev['log_sha256'])
            require(prediction==normalize(raw.read_bytes()) and normhash==prev['normalized_sha256'],'inertness control mismatch')
        predictions[row]=prediction
        (out/'predictions'/(row+'.log')).write_bytes(prediction)
    state['preflight']=True
    print('PREFLIGHT 4/4 predictions and 2/2 controls verified',flush=True)
    for c in cases:
        row,test=c['row'],c['test']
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
        valid=normal==normalize(predictions[row]) and result['normalized_sha256']==expected[row][1]
        relation='normalized' if row in ('1','2') else 'template'
        result['equality']=relation if valid else 'different'
        state[relation+'_equal']+=int(valid)
        result['predicted_log_equal']=valid
        rows.append(result)
        print(json.dumps(result),flush=True)
        require(good and valid and result['wall_seconds']<=600,'STOP row '+row)
        state['passed']+=1
    require(state['passed']==4 and state['normalized_equal']==2 and state['template_equal']==2,'slice count mismatch')
    status=0
except Exception as e:
    state['error']=str(e)
    print('STOP',str(e),flush=True)
finally:
    if 'modes' in globals():
        state['postflight']=all(inventory(p)==v and {str(f.relative_to(p)):f.stat().st_mode for f in p.rglob('*') if f.is_file()}==modes[p] for p,v in before.items()) and all(sha(p)==digest for p,digest in frozen.items()) and sha(build)==build_digest
    if not state['postflight']:
        status=1
    state['unexecuted']=[r['row'] for r in cases if r['row'] not in {v['row'] for v in rows}] if 'cases' in globals() else list(map(str,range(1,5)))
    (out/'ledger.json').write_text(json.dumps(rows,indent=2)+'\n')
    (out/'execution-boundary.json').write_text(json.dumps(state,indent=2)+'\n')
    (out/'SHA256SUMS').write_text(''.join(h+'  '+p+'\n' for p,h in sorted(inventory(out).items())))
    print(json.dumps(state),flush=True)
raise SystemExit(status)
PY
