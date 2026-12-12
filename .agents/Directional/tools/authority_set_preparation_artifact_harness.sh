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
source_sha = '148004c31decaf75c2487af7b5be856e894e5805'
workspace = Path(os.environ['GITHUB_WORKSPACE'])
gates = workspace / '.agents/Directional/gates'
state = dict(artifact=15973790617, source=source_sha, comparator=15969494940,
             planned=6, executed=0, passed=0,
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
    manifest=gates/'Architecture_M6_CP3_CB272_TB231_Authority_Set_Preparation_Slice_Case_Manifest.tsv'
    exact=gates/'Architecture_M6_CP3_CB272_TB231_Authority_Set_Preparation_Exact_Manifest.md'
    prior_manifest=gates/'Architecture_M6_CP3_CB271_TB230_Chart_Authority_Cost_Census_Slice_Case_Manifest.tsv'
    build=workspace/'.agents/Directional/Architecture_M6_CP3_CB272_P13_Authority_Set_Preparation_Code_Build_Record_20261206.md'
    frozen={workspace/'.agents/Directional'/p: digest for p,digest in {'gates/Architecture_M6_CP3_CB272_TB231_Authority_Set_Preparation_Slice_Case_Manifest.tsv': '11cc26821fb76b6d78aac3efcf470312c72d76a6607a754d1a2590ba61a60cb1', 'gates/Architecture_M6_CP3_CB272_TB231_Authority_Set_Preparation_Exact_Manifest.md': '30b29f386c7c8f9e7670111417613d1a2775a7804042bb235ccabe81925aa9c0', 'Architecture_M6_CP3_DEFN_P13_Authority_Set_Preparation_20261206.md': 'ae22a06d6c8f60f801aa9e1606e12e4d350716be343b9e0ddae7d8226225af1f', 'Architecture_M6_CP3_CB272_P13_Authority_Set_Preparation_Exact.diff': '4f7afb37f8c9e582697385120dce7c3b9b76d2261cf8c85b8c8477041fb3554b', 'gates/Architecture_M6_CP3_CB271_TB230_Chart_Authority_Cost_Census_Slice_Case_Manifest.tsv': '43be25771de725643100e564c59decd2b1f10ec36487d4bad3b34535a93d69b8'}.items()}
    build_digest='262219d4a57e4c8279be874c5b1be3612a76a9704bc72dc409217d04a6584455'
    verify(build,build_digest)
    for p,digest in frozen.items():
        verify(p,digest)
    cases,prior_cases=tsv(manifest),tsv(prior_manifest)
    require(len(cases)==6 and len({r['test'] for r in cases})==6 and len({r['identity'] for r in cases})==6,'case inventory mismatch')
    require([int(r['row']) for r in cases]==[1,2,3,4,5,6] and cases[:4]==prior_cases,'row inventory mismatch')
    for c in cases:
        require((c['kind'],c['expect'],c['asserted_site'],c['binary'])==('GUARD','PASS','-','directional_compiled_api_tests'),'unexpected registration')
    expected={}
    for line in exact.read_text().splitlines():
        m=re.fullmatch(r'\| (\d+) \| `([^`]+)` \| .*? \| `([0-9a-f]{64})` \|',line)
        if m:
            row,test,normhash=m.groups()
            expected[row]=(test,normhash)
    require(set(expected)=={'1','2','3','4','5','6'},'manifest log inventory mismatch')
    pkg,prior=root/'package',root/'comparator-tb230'
    download(15973790617,'d628c21ee3fca229d1f512f142d82a74704747788e1a83fd6de849c433e47ba3',pkg)
    download(15969494940,'7d5de5bfabfff0232f5dcca1162823c083770f680f1a519c3d2b8a847807da5a',prior)
    before[pkg]=package(pkg,'ee3fb15c20d507e078ac1c8276fa30c02f3ff0067e76e4fe0317d9942e11b5e7',23)
    before[prior]=package(prior,'a9647843d49e3afef5b0db9d7681168e14a8c4e9434cabf703674b9d06c61092',15)
    meta=pkg/'metadata'
    require((meta/'source-commit.txt').read_text().strip()==source_sha,'source mismatch')
    require(all((meta/n).read_text().strip()=='0' for n in ('build-exit-code.txt','preflight-exit-code.txt')),'compile/preflight failed')
    require(len(list(meta.glob('source-status-*.txt')))==5 and all(p.stat().st_size==0 for p in meta.glob('source-status-*.txt')),'dirty source')
    require({'runtimeExecution=false','exactArithmeticBackend=GMP'}<=set((meta/'command-boundary.txt').read_text().splitlines()),'compile boundary mismatch')
    require('libgmpxx.so' in (meta/'gmp-evidence.txt').read_text() and 'libgmp.so' in (meta/'gmp-evidence.txt').read_text(),'GMP link mismatch')
    require((meta/'compiled-targets.txt').read_text().splitlines()==['directional_compiled_api_tests'],'target mismatch')
    archive=pkg/'source'/('source-'+source_sha+'.tar.gz')
    verify(archive,'df84bae3971a8543212c21d6919b829f33da70a115089f541a20520d9a5d6455')
    extracted=root/'source'
    with tarfile.open(archive) as f:
        require(f.pax_headers.get('comment')==source_sha,'archive commit mismatch')
        f.extractall(extracted,filter='data')
    for base in (extracted,workspace):
        for name,(blob,digest) in {'include/directional/geometry/SourceChartTransitions.h': ('3187966244d03dddb27334d23fffb31a53adac23', '7d46217115cf2fe736fc1079a094555701839b5826e31a87db2a096f65d287af'), 'include/directional/validation/SourceAuthoritativeMeshValidator.h': ('aaea7724702381f75e39ab7345c0cfcc9d1f7868', '59547a3d35b5326b45987c72d208e8b2881be4743817162eb83052df3a794a74'), 'src/validation/SourceAuthoritativeMeshValidator.cpp': ('f36e91697e8a6911213640fa947ef46bb27b3ca5', '1265112dd70f84a58372de9926863263d12aab593ad1457f07d865ed2c3fa44f'), 'tests/SurfaceCellTracingDisplayTests.cpp': ('d81e4632893dce27f974f60334462645f3bd873e', '1db62909d8311452cad8cd98b91944269828632c25ac1c979b0960eda2a36158')}.items():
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
    require(prior_state['artifact']==15968977621 and prior_state['source']=='33801598dea09b09822c2f49ffa7821fa4a2f84a','TB230 source identity mismatch')
    require(prior_state['planned']==prior_state['executed']==prior_state['passed']==4 and prior_state['postflight'] and prior_state['preflight'] and not prior_state['unexecuted'],'TB230 comparator not complete')
    prior_ledger={str(r['row']):r for r in json.loads((prior/'ledger.json').read_text())}
    require(len(prior_ledger)==4,'comparator ledger inventory mismatch')
    oldname=prior_cases[2]['test']
    oldsuite=oldname.split('.')[0]
    verify(prior/'raw/3.log','fc0589b4c1e9e5b97c23649110560754125dd9ff677f2da19ba20c184b098a37')
    template=(prior/'raw/3.log').read_bytes()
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
        if row in ('1','2','3','4'):
            prev=prior_ledger[row]; raw=prior/'raw'/(row+'.log')
            require(prev['verdict']=='PASS' and prev['exit']==0 and prev['predicted_log_equal'],'comparator not PASS')
            require(all(prev[k]==c[k] for k in ('identity','test','binary')),'TB230 identity mismatch')
            verify(raw,prev['log_sha256'])
            require(prediction==normalize(raw.read_bytes()) and normhash==prev['normalized_sha256'],'inertness control mismatch')
        predictions[row]=prediction
        (out/'predictions'/(row+'.log')).write_bytes(prediction)
    state['preflight']=True
    print('PREFLIGHT 6/6 predictions and 4/4 controls verified',flush=True)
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
        relation='normalized' if row in ('1','2','3','4') else 'template'
        result['equality']=relation if valid else 'different'
        state[relation+'_equal']+=int(valid)
        result['predicted_log_equal']=valid
        if timing.exists():
            rss=re.search(r'Maximum resident set size \(kbytes\): (\d+)',timing.read_text())
            result['peak_rss_kib']=int(rss.group(1)) if rss else None
        rows.append(result)
        print(json.dumps(result),flush=True)
        require(good and valid and result['wall_seconds']<=600,'STOP row '+row)
        state['passed']+=1
    require(state['passed']==6 and state['normalized_equal']==4 and state['template_equal']==2,'slice count mismatch')
    status=0
except Exception as e:
    state['error']=str(e)
    print('STOP',str(e),flush=True)
finally:
    if 'modes' in globals():
        state['postflight']=all(inventory(p)==v and {str(f.relative_to(p)):f.stat().st_mode for f in p.rglob('*') if f.is_file()}==modes[p] for p,v in before.items()) and all(sha(p)==digest for p,digest in frozen.items()) and sha(build)==build_digest
    if not state['postflight']:
        status=1
    state['unexecuted']=[r['row'] for r in cases if r['row'] not in {v['row'] for v in rows}] if 'cases' in globals() else list(map(str,range(1,7)))
    (out/'ledger.json').write_text(json.dumps(rows,indent=2)+'\n')
    (out/'execution-boundary.json').write_text(json.dumps(state,indent=2)+'\n')
    (out/'SHA256SUMS').write_text(''.join(h+'  '+p+'\n' for p,h in sorted(inventory(out).items())))
    print(json.dumps(state),flush=True)
raise SystemExit(status)
PY
