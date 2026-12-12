#!/usr/bin/env bash
set -euo pipefail
[[ $# == 1 && $1 == --execute ]]
: "${RUNNER_TEMP:?}" "${TURN_ID:?}"
exec > >(tee "$RUNNER_TEMP/$TURN_ID.log") 2>&1
python3 - <<'PY'
import csv, hashlib, json, os, re, shutil, signal, stat, subprocess, tarfile, zipfile
from pathlib import Path

root = Path(os.environ['RUNNER_TEMP']) / os.environ['TURN_ID']
out = Path(str(root) + '-result')
for p in (root, out / 'raw', out / 'resources', out / 'predictions'):
    p.mkdir(parents=True, exist_ok=True)
source_sha = 'afb48d7c88e152a2576828a0f42a0c7470d80fe9'
workspace = Path(os.environ['GITHUB_WORKSPACE'])
gates = workspace / '.agents/Directional/gates'
state = dict(artifact=16003248949, source=source_sha, comparator=15996706533,
             planned=11, executed=0, passed=0,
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
    if i == 16003248949:
        with zipfile.ZipFile(z) as archive:
            mode = archive.getinfo('bin/directional_compiled_api_tests').external_attr >> 16
            require(mode == 0o100755, 'archived executable mode mismatch')
            print('ARCHIVED MODE', oct(mode), flush=True)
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
    manifest=workspace/'.agents/Directional'/'gates/Architecture_M6_CP3_CB275_TB234_Shared_Chart_Graph_Owner_Slice_Case_Manifest.tsv'
    exact=workspace/'.agents/Directional'/'gates/Architecture_M6_CP3_CB275_TB234_Shared_Chart_Graph_Owner_Exact_Manifest.md'
    prior_manifest=workspace/'.agents/Directional'/'gates/Architecture_M6_CP3_CB274_TB233_Validator_Chart_Authority_Once_Per_Call_Slice_Case_Manifest.tsv'
    build=workspace/'.agents/Directional'/'Architecture_M6_CP3_CB275_P13_Shared_Chart_Graph_Owner_Code_Build_Record_20261206.md'
    frozen={workspace/'.agents/Directional'/p: digest for p,digest in {'gates/Architecture_M6_CP3_CB275_TB234_Shared_Chart_Graph_Owner_Slice_Case_Manifest.tsv': 'b77bc5bc6f429cf78b17e8dbf7df76e485c5569b62a0d4322188f79d6fb69805', 'gates/Architecture_M6_CP3_CB275_TB234_Shared_Chart_Graph_Owner_Exact_Manifest.md': '78bbac02d5a3496445cd4d407fa1936b635f340168db95d8a9069386d403ee8e', 'Architecture_M6_CP3_DEFN_P13_Shared_Chart_Graph_Owner_20261206.md': '387b98fd869dd716056a22fe50b956c58f9502c14fc595ab77671395687c9e40', 'Architecture_M6_CP3_CB275_P13_Shared_Chart_Graph_Owner_Exact.diff': '263e68edd32f950d21baa9a73dcb956e050a756216833c453d77a3f88bc19f20', 'gates/Architecture_M6_CP3_CB274_TB233_Validator_Chart_Authority_Once_Per_Call_Slice_Case_Manifest.tsv': 'b37d8bd1e50cbd25d041d2712b912a225c2effef83303311aea09df8cfc156fa'}.items()}
    build_digest='151dfda5b86d10114298d492d143f4ce5651f89b5ef7020b5bd66bc30fb9ea8f'
    verify(build,build_digest)
    for p,digest in frozen.items():
        verify(p,digest)
    require(manifest.read_bytes().splitlines(keepends=True)[:9] == prior_manifest.read_bytes().splitlines(keepends=True), 'inherited TSV bytes differ')
    cases,prior_cases=tsv(manifest),tsv(prior_manifest)
    require(len(cases)==11 and len({r['test'] for r in cases})==11 and len({r['identity'] for r in cases})==11,'case inventory mismatch')
    require([int(r['row']) for r in cases]==list(range(1,12)) and cases[:8]==prior_cases,'row inventory mismatch')
    for c in cases:
        require((c['kind'],c['expect'],c['asserted_site'],c['binary'])==('GUARD','PASS','-','directional_compiled_api_tests'),'unexpected registration')
    expected={}
    for line in exact.read_text().splitlines():
        m=re.fullmatch(r'\| (\d+) \| `([^`]+)` \| .*? \| `([0-9a-f]{64})` \|',line)
        if m:
            row,test,normhash=m.groups()
            expected[row]=(test,normhash)
    require(set(expected)==set(map(str,range(1,12))),'manifest log inventory mismatch')
    pkg,prior=root/'package',root/'comparator-tb233'
    download(16003248949,'65a694886461aacd7543473987ba3f62b9759861047470d82427c7a357e5af87',pkg)
    download(15996706533,'5ef2366195b224455d56f690129bb0dad8851251241b787016b5fd126c79465f',prior)
    before[pkg]=package(pkg,'c9b134d9da485d229df2b8f14a13e697412a86ec77cd6c794df523ce83b32522',23)
    before[prior]=package(prior,'3cc943c85d802866991067df3328bcb5126db776defb0294d0de8228597b5efd',27)
    meta=pkg/'metadata'
    require((meta/'source-commit.txt').read_text().strip()==source_sha,'source mismatch')
    require(all((meta/n).read_text().strip()=='0' for n in ('build-exit-code.txt','preflight-exit-code.txt')),'compile/preflight failed')
    require(len(list(meta.glob('source-status-*.txt')))==5 and all(p.stat().st_size==0 for p in meta.glob('source-status-*.txt')),'dirty source')
    require({'runtimeExecution=false','exactArithmeticBackend=GMP'}<=set((meta/'command-boundary.txt').read_text().splitlines()),'compile boundary mismatch')
    require('libgmpxx.so' in (meta/'gmp-evidence.txt').read_text() and 'libgmp.so' in (meta/'gmp-evidence.txt').read_text(),'GMP link mismatch')
    require((meta/'compiled-targets.txt').read_text().splitlines()==['directional_compiled_api_tests'],'target mismatch')
    archive=pkg/'source'/('source-'+source_sha+'.tar.gz')
    verify(archive,'5e77cfe659ab8570512dbcb4c2503ac1a93bf8ee8368e2ce87e051ce6dc724f3')
    extracted=root/'source'
    with tarfile.open(archive) as f:
        require(f.pax_headers.get('comment')==source_sha,'archive commit mismatch')
    extracted.mkdir()
    subprocess.run(['tar', '-xzf', str(archive), '-C', str(extracted)], check=True)
    for base in (extracted,workspace):
        for name,(blob,digest) in {'include/directional/geometry/PureQuadCompletion.h': ('ffcb099cb8025ab2ae29c9b28a91f90e5de4157b', '02d7d05b5b89ec0f3a718e48bc7e290167ca9c36d35d604e90f896911ecb8451'), 'src/geometry/PureQuadCompletion.cpp': ('358817e8c4d8aba7c0fe3dd0f2f9c063313be1fb', '1dfb00b350913d777a3ab44649f4e589bd09c7665861ab215479a94e808300db'), 'tests/SurfaceCellTracingDisplayTests.cpp': ('d70e037023966ca6f0e9758710fce92d2c29d338', '25283ef8fff5af950863c6b035fa9cf2cdf97562cf6b9e9eef4b9a8684dbe1bb')}.items():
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
    require(stat.S_IMODE(binary.stat().st_mode)==0o755,'view executable mode mismatch')
    require(stat.S_IMODE((pkg/'bin'/binary.name).stat().st_mode)==0o755,'package executable mode mismatch')
    verify(binary,'b23e936dc11084caa7ec837af81123808dec3584397fe57a078f93efa93ed94b')
    deps=subprocess.check_output(['ldd',str(binary)],text=True)
    require('not found' not in deps and 'libgmp.so' in deps and 'libgmpxx.so' in deps,'GMP dependency mismatch')
    (out/'dependencies.txt').write_text(deps)
    prior_state=json.loads((prior/'execution-boundary.json').read_text())
    require(prior_state['artifact']==15995127687 and prior_state['source']=='5990c61d123c170fbb9b8d89b6bb1d9c34b38e61','TB233 source identity mismatch')
    require(prior_state['planned']==prior_state['executed']==prior_state['passed']==8 and prior_state['postflight'] and prior_state['preflight'] and not prior_state['unexecuted'],'TB233 comparator not complete')
    require(prior_state['normalized_equal']==7 and prior_state['template_equal']==1 and not any(prior_state[k] for k in ('compile','configure','relink','repair','benchmark')), 'TB233 boundary mismatch')
    prior_ledger={str(r['row']):r for r in json.loads((prior/'ledger.json').read_text())}
    require(len(prior_ledger)==8,'comparator ledger inventory mismatch')
    oldname=prior_cases[7]['test']
    oldsuite=oldname.split('.')[0]
    verify(prior/'raw/8.log','f7bbae1f34c18f481861dd3de5fa45008b57080aca0b34349071997982d0c65b')
    template=(prior/'raw/8.log').read_bytes()
    def template_prediction(name):
        suite=name.split('.')[0]
        data=template.replace(oldname.encode(),name.encode())
        data=re.sub(rb'(?m)^(\[----------\] 1 test from )'+oldsuite.encode()+rb'(?=\s*(?:\(|$))',lambda m:m.group(1)+suite.encode(),data)
        prediction=normalize(data)
        require(len(prediction.splitlines())==346,'template length mismatch')
        return prediction
    for row in ('3', '4', '5', '8'):
        require(hashlib.sha256(template_prediction(expected[row][0])).hexdigest()==expected[row][1], 'template control mismatch: '+row)
    predictions={}
    for c in cases:
        row,test=c['row'],c['test']
        pinned,normhash=expected[row]
        require(pinned==test,'manifest test mismatch')
        prediction=template_prediction(test) if int(row) >= 9 else normalize((prior/'raw'/(row+'.log')).read_bytes())
        require(hashlib.sha256(prediction).hexdigest()==normhash,'predicted log pin mismatch: '+row)
        if int(row) <= 8:
            prev=prior_ledger[row]; raw=prior/'raw'/(row+'.log')
            require(prev['verdict']=='PASS' and prev['exit']==0 and prev['predicted_log_equal'],'comparator not PASS')
            require(all(prev[k]==c[k] for k in ('identity','test','binary')),'TB233 identity mismatch')
            verify(raw,prev['log_sha256'])
            require(prediction==normalize(raw.read_bytes()) and normhash==prev['normalized_sha256'],'inertness control mismatch')
        predictions[row]=prediction
        (out/'predictions'/(row+'.log')).write_bytes(prediction)
    state['preflight']=True
    print('PREFLIGHT 11/11 predictions and 8/8 inherited controls verified',flush=True)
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
        result=dict(row=row,identity=c['identity'],test=test,binary=c['binary'],exit=code,verdict='PASS' if good else 'ABNORMAL' if code==124 or code<0 or code>=128 or not run else 'RED',log_sha256=sha(raw),normalized_sha256=hashlib.sha256(normal).hexdigest(),wall_seconds=elapsed(timing) if code!=124 and timing.is_file() else None)
        valid=normal==normalize(predictions[row]) and result['normalized_sha256']==expected[row][1]
        relation='normalized' if int(row) <= 8 else 'template'
        result['equality']=relation if valid else 'different'
        state[relation+'_equal']+=int(valid)
        result['predicted_log_equal']=valid
        if timing.exists():
            rss=re.search(r'Maximum resident set size \(kbytes\): (\d+)',timing.read_text())
            result['peak_rss_kib']=int(rss.group(1)) if rss else None
        rows.append(result)
        print(json.dumps(result),flush=True)
        require(good and valid and result['wall_seconds'] is not None and result['wall_seconds']<=600,'STOP row '+row)
        state['passed']+=1
    require(state['passed']==11 and state['normalized_equal']==8 and state['template_equal']==3,'slice count mismatch')
    status=0
except Exception as e:
    state['error']=str(e)
    print('STOP',str(e),flush=True)
finally:
    if 'modes' in globals():
        state['postflight']=all(inventory(p)==v and {str(f.relative_to(p)):f.stat().st_mode for f in p.rglob('*') if f.is_file()}==modes[p] for p,v in before.items()) and all(sha(p)==digest for p,digest in frozen.items()) and sha(build)==build_digest
    if not state['postflight']:
        status=1
    state['unexecuted']=[r['row'] for r in cases if r['row'] not in {v['row'] for v in rows}] if 'cases' in globals() else list(map(str,range(1,12)))
    (out/'ledger.json').write_text(json.dumps(rows,indent=2)+'\n')
    (out/'execution-boundary.json').write_text(json.dumps(state,indent=2)+'\n')
    (out/'SHA256SUMS').write_text(''.join(h+'  '+p+'\n' for p,h in sorted(inventory(out).items())))
    print(json.dumps(state),flush=True)
raise SystemExit(status)
PY
