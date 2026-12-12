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
source_sha = 'ed9948cf7107b922833965bb5d110e44ba490ff3'
workspace = Path(os.environ['GITHUB_WORKSPACE'])
gates = workspace / '.agents/Directional/gates'
state = dict(artifact=15977686495, source=source_sha, comparator=15974525450,
             planned=7, executed=0, passed=0,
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
    if i == 15977686495:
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
    manifest=gates/'Architecture_M6_CP3_CB273_TB232_Chart_Authority_Tally_Scope_Slice_Case_Manifest.tsv'
    exact=gates/'Architecture_M6_CP3_CB273_TB232_Chart_Authority_Tally_Scope_Exact_Manifest.md'
    prior_manifest=gates/'Architecture_M6_CP3_CB272_TB231_Authority_Set_Preparation_Slice_Case_Manifest.tsv'
    build=workspace/'.agents/Directional/Architecture_M6_CP3_CB273_P13_Chart_Authority_Tally_Scope_Code_Build_Record_20261206.md'
    frozen={workspace/'.agents/Directional'/p: digest for p,digest in {'gates/Architecture_M6_CP3_CB273_TB232_Chart_Authority_Tally_Scope_Slice_Case_Manifest.tsv': '357bc4e17dc625d738adf2a27d247a0aeaf9abfda0d32855d0371844f8655160', 'gates/Architecture_M6_CP3_CB273_TB232_Chart_Authority_Tally_Scope_Exact_Manifest.md': '1b5587e33907c31af16e9d29c292d7136f36f8272653b1fc310a43115e01c54b', 'Architecture_M6_CP3_DEFN_P13_Chart_Authority_Tally_Scope_20261206.md': '6f3bd1c6e9d3f530880c367d1b16a6e7f3acde49da75d2ea18057e24044be5fd', 'Architecture_M6_CP3_CB273_P13_Chart_Authority_Tally_Scope_Exact.diff': '4fd3cdbc042de2a6ff380a0a3b4aaeca4a9b210c1c9022bb947035f7acce90f8', 'gates/Architecture_M6_CP3_CB272_TB231_Authority_Set_Preparation_Slice_Case_Manifest.tsv': '11cc26821fb76b6d78aac3efcf470312c72d76a6607a754d1a2590ba61a60cb1'}.items()}
    build_digest='6f0d783d563fa9ea7c09e669f00b280736a2103b3a90961a442538f404f51d42'
    verify(build,build_digest)
    for p,digest in frozen.items():
        verify(p,digest)
    require(manifest.read_bytes().splitlines(keepends=True)[:7] == prior_manifest.read_bytes().splitlines(keepends=True), 'inherited TSV bytes differ')
    cases,prior_cases=tsv(manifest),tsv(prior_manifest)
    require(len(cases)==7 and len({r['test'] for r in cases})==7 and len({r['identity'] for r in cases})==7,'case inventory mismatch')
    require([int(r['row']) for r in cases]==[1,2,3,4,5,6,7] and cases[:6]==prior_cases,'row inventory mismatch')
    for c in cases:
        require((c['kind'],c['expect'],c['asserted_site'],c['binary'])==('GUARD','PASS','-','directional_compiled_api_tests'),'unexpected registration')
    expected={}
    for line in exact.read_text().splitlines():
        m=re.fullmatch(r'\| (\d+) \| `([^`]+)` \| .*? \| `([0-9a-f]{64})` \|',line)
        if m:
            row,test,normhash=m.groups()
            expected[row]=(test,normhash)
    require(set(expected)=={'1','2','3','4','5','6','7'},'manifest log inventory mismatch')
    pkg,prior=root/'package',root/'comparator-tb231'
    download(15977686495,'ced2067f1b636a25d63160e5a0de26cc7354100b8c262dff870ebcf56e3f8cfd',pkg)
    download(15974525450,'de8663018cc1b120e3e63ed4c574e86b39d245f845cbc4d02accdbd3c012d368',prior)
    before[pkg]=package(pkg,'a83dce974db72ff797c516159070250b74fbf0956ce9e74769171a88a1dfede0',23)
    before[prior]=package(prior,'61c1bb94531d188d303106d789b191c0be5682fac6af5bf92d52485575d071dd',21)
    meta=pkg/'metadata'
    require((meta/'source-commit.txt').read_text().strip()==source_sha,'source mismatch')
    require(all((meta/n).read_text().strip()=='0' for n in ('build-exit-code.txt','preflight-exit-code.txt')),'compile/preflight failed')
    require(len(list(meta.glob('source-status-*.txt')))==5 and all(p.stat().st_size==0 for p in meta.glob('source-status-*.txt')),'dirty source')
    require({'runtimeExecution=false','exactArithmeticBackend=GMP'}<=set((meta/'command-boundary.txt').read_text().splitlines()),'compile boundary mismatch')
    require('libgmpxx.so' in (meta/'gmp-evidence.txt').read_text() and 'libgmp.so' in (meta/'gmp-evidence.txt').read_text(),'GMP link mismatch')
    require((meta/'compiled-targets.txt').read_text().splitlines()==['directional_compiled_api_tests'],'target mismatch')
    archive=pkg/'source'/('source-'+source_sha+'.tar.gz')
    verify(archive,'06775fdbadb0b9c867bacafb0c7f25d4da2c0c63a41d995335c7184173abcfae')
    extracted=root/'source'
    with tarfile.open(archive) as f:
        require(f.pax_headers.get('comment')==source_sha,'archive commit mismatch')
        f.extractall(extracted,filter='data')
    for base in (extracted,workspace):
        for name,(blob,digest) in {'include/directional/geometry/SourceChartTransitions.h': ('1c5ebbcd0a68a6c5a4139f33c7051839e0bdebab', 'dfe186e7d28984aeb4334cac9359ff9ca4bfad6a3ef2c41d4b9db0bbeb8b2d40'), 'include/directional/validation/SourceAuthoritativeMeshValidator.h': ('2810acc5bb3f1e7c0934057c2a82909984499c56', '3ee3e2509045560c652d8bab5677bcd8da5dcea8e6079b0a0bc7756870ac1ac1'), 'src/validation/SourceAuthoritativeMeshValidator.cpp': ('bf756e20b0cbb8e1fe3835c2e1cc1d95e7236de6', '9f00c94cbd28ee6906433392dcf52a997ff6f9124077e72b135a0d46100013ed'), 'tests/SurfaceCellTracingDisplayTests.cpp': ('568ec82d26a0af1a7016644556be2a9080803099', '963a9665a4561df21a7307a77bda10cc06c1ad4cb506ac560a6c10f77b0bcfb9')}.items():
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
    verify(binary,'d6f6c0663574f76d84cf16fdd26b38958bfa6db51c00ff562dfa096d21419efa')
    deps=subprocess.check_output(['ldd',str(binary)],text=True)
    require('not found' not in deps and 'libgmp.so' in deps and 'libgmpxx.so' in deps,'GMP dependency mismatch')
    (out/'dependencies.txt').write_text(deps)
    prior_state=json.loads((prior/'execution-boundary.json').read_text())
    require(prior_state['artifact']==15973790617 and prior_state['source']=='148004c31decaf75c2487af7b5be856e894e5805','TB231 source identity mismatch')
    require(prior_state['planned']==prior_state['executed']==prior_state['passed']==6 and prior_state['postflight'] and prior_state['preflight'] and not prior_state['unexecuted'],'TB231 comparator not complete')
    prior_ledger={str(r['row']):r for r in json.loads((prior/'ledger.json').read_text())}
    require(len(prior_ledger)==6,'comparator ledger inventory mismatch')
    oldname=prior_cases[4]['test']
    oldsuite=oldname.split('.')[0]
    verify(prior/'raw/5.log','a2f2fcff42afdc98cf00687b1bc1467c2269bb5806b4bea09b08c82665a4188e')
    template=(prior/'raw/5.log').read_bytes()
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
        prediction=template_prediction(test) if row in ('3','6','7') else normalize((prior/'raw'/(row+'.log')).read_bytes())
        require(hashlib.sha256(prediction).hexdigest()==normhash,'predicted log pin mismatch: '+row)
        if row in ('1','2','3','4','5','6'):
            prev=prior_ledger[row]; raw=prior/'raw'/(row+'.log')
            require(prev['verdict']=='PASS' and prev['exit']==0 and prev['predicted_log_equal'],'comparator not PASS')
            require(all(prev[k]==c[k] for k in ('identity','test','binary')),'TB231 identity mismatch')
            verify(raw,prev['log_sha256'])
            require(prediction==normalize(raw.read_bytes()) and normhash==prev['normalized_sha256'],'inertness control mismatch')
        predictions[row]=prediction
        (out/'predictions'/(row+'.log')).write_bytes(prediction)
    state['preflight']=True
    print('PREFLIGHT 7/7 predictions and 6/6 controls verified',flush=True)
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
        relation='normalized' if row in ('1','2','3','4','5','6') else 'template'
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
    require(state['passed']==7 and state['normalized_equal']==6 and state['template_equal']==1,'slice count mismatch')
    status=0
except Exception as e:
    state['error']=str(e)
    print('STOP',str(e),flush=True)
finally:
    if 'modes' in globals():
        state['postflight']=all(inventory(p)==v and {str(f.relative_to(p)):f.stat().st_mode for f in p.rglob('*') if f.is_file()}==modes[p] for p,v in before.items()) and all(sha(p)==digest for p,digest in frozen.items()) and sha(build)==build_digest
    if not state['postflight']:
        status=1
    state['unexecuted']=[r['row'] for r in cases if r['row'] not in {v['row'] for v in rows}] if 'cases' in globals() else list(map(str,range(1,8)))
    (out/'ledger.json').write_text(json.dumps(rows,indent=2)+'\n')
    (out/'execution-boundary.json').write_text(json.dumps(state,indent=2)+'\n')
    (out/'SHA256SUMS').write_text(''.join(h+'  '+p+'\n' for p,h in sorted(inventory(out).items())))
    print(json.dumps(state),flush=True)
raise SystemExit(status)
PY
