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
source_sha = '09c7fd2b6c2ce622df82e45f076ec332640edd24'
workspace = Path(os.environ['GITHUB_WORKSPACE'])
gates = workspace / '.agents/Directional/gates'
state = dict(artifact=15950371183, source=source_sha, comparator=15946492790,
             planned=35, executed=0, passed=0,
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
    manifest=gates/'Architecture_M6_CP3_CB269_TB228_Region_Certificate_Charge_Slice_Case_Manifest.tsv'
    exact=gates/'Architecture_M6_CP3_CB269_TB228_Region_Certificate_Charge_Exact_Manifest.md'
    definition=workspace/'.agents/Directional/Architecture_M6_CP3_DEFN_P13_Region_Certificate_Charge_20261205.md'
    diff=workspace/'.agents/Directional/Architecture_M6_CP3_CB269_P13_Region_Certificate_Charge_Exact.diff'
    prior_manifest=gates/'Architecture_M6_CP3_CB268_TB227_Region_Support_Charge_Slice_Case_Manifest.tsv'
    build=workspace/'.agents/Directional/Architecture_M6_CP3_CB269_P13_Region_Certificate_Charge_Code_Build_Record_20261205.md'
    frozen={manifest:'9e99149614dcbac03458a3066a39f416e4971cedc4f6b2a8ec5f498d3e146bcb',
            exact:'caad9912311e8ad5c9ede01634fcfd91bd7f13f5a6cd751e85e935182dacf9d9',
            definition:'e1072eb06504e66dbbf56be0ede451c8b466174a5977cf444da5e16546434d75',
            diff:'5f4320983a872bc339b8e4b5355d6bfcd042d3de79b4bf3d34128e514ffc03d4',
            prior_manifest:'90b5c685725a5b45c8803a820baa22fb54ae3bd83806e38dce8542e70053d39e'}
    build_digest='03cd4f248ca89a46a11b6a78c710ee44d61fdce1d4be70f40ed45d81e0b5151e'
    verify(build,build_digest)
    for p,digest in frozen.items():
        verify(p,digest)
    cases,prior_cases=tsv(manifest),tsv(prior_manifest)
    require(len(cases)==35 and len({r['test'] for r in cases})==35 and len({r['identity'] for r in cases})==35,'case inventory mismatch')
    require([int(r['row']) for r in cases]==list(range(1,36)) and len(prior_cases)==32,'row inventory mismatch')
    require(cases[:32]==prior_cases and manifest.read_bytes().startswith(prior_manifest.read_bytes()),'inherited TSV mismatch')
    for c in cases:
        require((c['kind'],c['expect'],c['asserted_site'],c['binary'])==('GUARD','PASS','-','directional_compiled_api_tests'),'unexpected registration')
    expected={}
    for line in exact.read_text().splitlines():
        m=re.fullmatch(r'\| (\d+) \| `([^`]+)` \| (.*?) \| (?:`([0-9a-f]{64})`|—) \| `([0-9a-f]{64})` \|',line)
        if m:
            row,test,relation,rawhash,normhash=m.groups()
            expected[row]=(test,rawhash,normhash)
    require(set(expected)=={str(i) for i in range(1,36)},'manifest log inventory mismatch')
    pkg,prior=root/'package',root/'comparator-tb227'
    download(15950371183,'60870ea283022df8f4accc9bce8941f7b083e93bfd0bf7ed815f1fcdd7f8a37b',pkg)
    download(15946492790,'322805036cf76a0762b14a01798a6be83b8636eb179e47b6f5da82195a10cbcf',prior)
    before[pkg]=package(pkg,'f1a7b1216d8fc1dff88bee0be5ca1d40653c43f71cf304bb04c35239cfd10504',28)
    before[prior]=package(prior,None,99)
    meta=pkg/'metadata'
    require((meta/'source-commit.txt').read_text().strip()==source_sha,'source mismatch')
    require(all((meta/n).read_text().strip()=='0' for n in ('build-exit-code.txt','preflight-exit-code.txt')),'compile/preflight failed')
    require(len(list(meta.glob('source-status-*.txt')))==5 and all(p.stat().st_size==0 for p in meta.glob('source-status-*.txt')),'dirty source')
    require({'runtimeExecution=false','exactArithmeticBackend=GMP'}<=set((meta/'command-boundary.txt').read_text().splitlines()),'compile boundary mismatch')
    require('libgmpxx.so' in (meta/'gmp-evidence.txt').read_text() and 'libgmp.so' in (meta/'gmp-evidence.txt').read_text(),'GMP link mismatch')
    require(len((meta/'compiled-targets.txt').read_text().splitlines())==8,'target count mismatch')
    archive=pkg/'source'/('source-'+source_sha+'.tar.gz')
    verify(archive,'8936d4e4eb3d3c90c83ee6dc70a5de159eac596cd3189ecd8e01231adbd93749')
    extracted=root/'source'
    with tarfile.open(archive) as f:
        require(f.pax_headers.get('comment')==source_sha,'archive commit mismatch')
        f.extractall(extracted,filter='data')
    post={}
    for line in exact.read_text().splitlines():
        m=re.match(r'^\| `((?:include|src|tests)/[^`]+)` \| `[0-9a-f]{40}` \| `([0-9a-f]{40})` \| `[0-9a-f]{64}` \| `([0-9a-f]{64})` \|',line)
        if m:
            path,blob,digest=m.groups()
            post[path]=(digest,blob)
    require(len(post)==5,'post blob inventory mismatch')
    for base in (extracted,workspace):
        for path,(digest,blob) in post.items():
            p=base/path
            verify(p,digest)
            require(subprocess.check_output(['git','hash-object','--no-filters',str(p)],text=True).strip()==blob,'post blob mismatch: '+path)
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
    require(len(list((pkg/'bin').iterdir()))==6 and all(os.access(p,os.X_OK) for p in (pkg/'bin').iterdir()),'missing executable mode')
    binary=view/'bin/directional_compiled_api_tests'
    require(os.access(binary,os.X_OK),'missing view executable mode')
    deps=subprocess.check_output(['ldd',str(binary)],text=True)
    require('not found' not in deps and 'libgmp.so' in deps and 'libgmpxx.so' in deps,'GMP dependency mismatch')
    (out/'dependencies.txt').write_text(deps)
    prior_state=json.loads((prior/'execution-boundary.json').read_text())
    require(prior_state['planned']==prior_state['executed']==prior_state['passed']==32 and prior_state['postflight'] and prior_state['preflight'] and not prior_state['unexecuted'],'TB227 comparator not complete')
    prior_ledger={str(r['row']):r for r in json.loads((prior/'ledger.json').read_text())}
    require(len(prior_ledger)==32,'comparator ledger inventory mismatch')
    oldname=prior_cases[14]['test']
    oldsuite=oldname.split('.')[0]
    template=(prior/'raw/15.log').read_bytes()
    def template_prediction(name):
        suite=name.split('.')[0]
        data=template.replace(oldname.encode(),name.encode())
        data=re.sub(rb'(?m)^(\[----------\] 1 test from )'+oldsuite.encode()+rb'(?=\s*(?:\(|$))',lambda m:m.group(1)+suite.encode(),data)
        prediction=normalize(data)
        require(len(prediction.splitlines())==346,'template length mismatch')
        return prediction
    for n in (31,32):
        require(hashlib.sha256(template_prediction(cases[n-1]['test'])).hexdigest()==expected[str(n)][2],'template control mismatch')
    predictions={}
    for c in cases:
        row,test=c['row'],c['test']; n=int(row)
        pinned,rawhash,normhash=expected[row]
        require(pinned==test,'manifest test mismatch')
        if n<=32:
            prev=prior_ledger[row]
            require(prev['verdict']=='PASS' and prev['exit']==0 and prev['predicted_log_equal'],'comparator not PASS')
            require(all(prev[k]==c[k] for k in ('identity','test','binary')),'TB227 identity mismatch')
            p=prior/'raw'/(row+'.log'); verify(p,rawhash)
            require(prev['log_sha256']==rawhash and prev['normalized_sha256']==normhash,'comparator ledger hash mismatch')
            prediction=p.read_bytes()
        else:
            require(rawhash is None,'unexpected raw comparator for template')
            prediction=template_prediction(test)
        require(hashlib.sha256(normalize(prediction)).hexdigest()==normhash,'predicted log pin mismatch: '+row)
        predictions[row]=prediction
    for row,prediction in predictions.items():
        (out/'predictions'/(row+'.log')).write_bytes(normalize(prediction))
    state['preflight']=True
    print('PREFLIGHT 35/35 predictions verified',flush=True)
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
        if n<=32:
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
    require(state['passed']==35 and state['exact_equal']+state['normalized_equal']==32 and state['template_equal']==3,'slice count mismatch')
    status=0
except Exception as e:
    state['error']=str(e)
    print('STOP',str(e),flush=True)
finally:
    if 'modes' in globals():
        state['postflight']=all(inventory(p)==v and {str(f.relative_to(p)):f.stat().st_mode for f in p.rglob('*') if f.is_file()}==modes[p] for p,v in before.items()) and all(sha(p)==digest for p,digest in frozen.items()) and sha(build)==build_digest
    if not state['postflight']:
        status=1
    state['unexecuted']=[r['row'] for r in cases if r['row'] not in {v['row'] for v in rows}] if 'cases' in globals() else list(map(str,range(1,36)))
    (out/'ledger.json').write_text(json.dumps(rows,indent=2)+'\n')
    (out/'execution-boundary.json').write_text(json.dumps(state,indent=2)+'\n')
    (out/'SHA256SUMS').write_text(''.join(h+'  '+p+'\n' for p,h in sorted(inventory(out).items())))
    print(json.dumps(state),flush=True)
raise SystemExit(status)
PY
