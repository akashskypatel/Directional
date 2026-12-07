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
source_sha = '235a494582e4a41b65f69acdd9b7f68a41a3f0e1'
workspace = Path(os.environ['GITHUB_WORKSPACE'])
gates = workspace / '.agents/Directional/gates'
state = dict(artifact=16016014126, source=source_sha, comparator=16012560252,
             planned=14, executed=0, passed=0,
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
    if i == 16016014126:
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
    manifest=workspace/'.agents/Directional'/'gates/Architecture_M6_CP3_CB277_TB236_Chain_Vertex_Lineage_Producer_Slice_Case_Manifest.tsv'
    exact=workspace/'.agents/Directional'/'gates/Architecture_M6_CP3_CB277_TB236_Chain_Vertex_Lineage_Producer_Exact_Manifest.md'
    prior_manifest=workspace/'.agents/Directional'/'gates/Architecture_M6_CP3_CB276_TB235_Chain_Lineage_Gate_Witness_Slice_Case_Manifest.tsv'
    build=workspace/'.agents/Directional'/'Architecture_M6_CP3_CB277_P13_Chain_Vertex_Lineage_Producer_Code_Build_Record_20261206.md'
    build_digest='1aa84a22a05e3f2b685e2c120bb379edcfcd1323c8204c4dd09950a284369883'
    report=workspace/'.agents/Directional'/'Architecture_M6_CP3_TB235_Chain_Lineage_Gate_Witness_Slice_Execution_Report_20261206.md'
    report_digest='b225df98b07de0020dcd9f59e84e3499045e98402432838e76be058cd8db9874'
    frozen={workspace/'.agents/Directional'/p: digest for p,digest in {'gates/Architecture_M6_CP3_CB277_TB236_Chain_Vertex_Lineage_Producer_Slice_Case_Manifest.tsv': '9ddbf81fcd156d855ce45910a15db7282ad151b205c187480385443e1f46182a', 'gates/Architecture_M6_CP3_CB277_TB236_Chain_Vertex_Lineage_Producer_Exact_Manifest.md': '89d68ed49c4b94c9d2ec6db94eaa5dfc9ade31701994c49ee1fc0e251ea3e949', 'gates/Architecture_M6_CP3_CB276_TB235_Chain_Lineage_Gate_Witness_Slice_Case_Manifest.tsv': 'b0bfca1eb9f51ae5df3bf058b12b9d15c4ab572ed9a854091ffe8dd2acba5ff9', 'Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Lineage_Producer_20261206.md': 'c984641a9d635b0cadc7b80bef6c7aedfeb8233811a859b11e2227b5b0594c02', 'Architecture_M6_CP3_CB277_P13_Chain_Vertex_Lineage_Producer_Exact.diff': 'bc9e87887ceb0619615b68c516a0d5d3db441c56a0ec196e3190173278302b85'}.items()}
    verify(build,build_digest)
    verify(report,report_digest)
    for p,digest in frozen.items():
        verify(p,digest)
    require(manifest.read_bytes().splitlines(keepends=True)[:-1] == prior_manifest.read_bytes().splitlines(keepends=True), 'inherited TSV bytes differ')
    cases,prior_cases=tsv(manifest),tsv(prior_manifest)
    require(len(cases)==14 and len({r['test'] for r in cases})==14 and len({r['identity'] for r in cases})==14,'case inventory mismatch')
    require([int(r['row']) for r in cases]==list(range(1,15)) and cases[:13]==prior_cases,'row inventory mismatch')
    for c in cases:
        require((c['kind'],c['expect'],c['asserted_site'],c['binary'])==('GUARD','PASS','-','directional_compiled_api_tests'),'unexpected registration')
    expected={'1': ('RegionQuadMeshChain.SphereChainVertexChartSetsPassTheOwnerCheck', '4ca8b5312f8a7a477f18034d330026e34746be0415f4512caeae8151618fcc8e'), '2': ('RegionQuadMeshChain.SphereChainVertexChartSetWithANonIncidentChartIsRefused', '774895c2b0e292de1a3dfd631f032119df844c809d5bad8e613d8b521c9af6c1'), '3': ('RegionQuadMeshChain.SphereChainChartAuthorityPassVisitsEveryVertexRecordPerQuad', '1a4b602432a5ff0fd23923ca25ffdc6c91a1ffb8c26284e585930b91bed23e65'), '4': ('RegionQuadMeshChain.SphereChainOwnerCheckBuildsOneChartGraphPerVertex', 'f48ea13f56d7a08c9593785cf147c6c829e054835c5c3bfc585b23c3d527323e'), '5': ('RegionQuadMeshChain.SphereChainPreparedChartAuthorityResolvesEveryQuadAsThePerCallPass', 'ecca27ff3e13df4c9541e62b9e13e4bb4eb48fb0054e0b23bf234cd8181ca42a'), '6': ('RegionQuadMeshChain.SphereChainPreparedChartAuthorityRefusesAsThePerCallPass', '0fb8b1ade6b55a4515e1519e990635f71e4076c502039c22e7e06f07fce246f2'), '7': ('RegionQuadMeshChain.ChartAuthorityTalliesAreInactiveOutsideScopedOptIn', 'd8790bbc4085b6847f1598353ee7b08549d6d3d1e5e5cb449d0631a12345742a'), '8': ('RegionQuadMeshChain.SphereChainValidatorPreparesAuthorityOnceWithScopedTally', 'a373cf85ed505cf931fb4c50ba99ba85063a96e18c47c3e1f9408cf8ae854500'), '9': ('RegionQuadMeshChain.SphereChainOwnerCheckWithASharedChartGraphMatchesThePerCallCheck', '4375977e6f9e4662b015a56a050a00d6ac0673144bc11357ae5befc711e1446b'), '10': ('RegionQuadMeshChain.SphereChainSharedChartGraphOwnerCheckRefusesANonIncidentChart', '8ec3f37921f831d06a375e50f28b1ef473549eb96f7b735602f73537f0ea8333'), '11': ('RegionQuadMeshChain.SphereChainOwnerCheckIgnoresAWrongBindingChartGraph', 'b8d37865613f5247bfefb425d1b586a6303842f52c3ce2ef7620ea47bbfaec1f'), '12': ('AssembledQuadMeshProvenance.SphereChainMeshFailsTheCompletedOutputLineageGate', '3795e61b907c2d9c3c66dfd8570bcfe5407c52f143cd784f5e52b69fa728664d'), '13': ('AssembledQuadMeshProvenance.SphereChainLineageGateReadsVertexThenQuadLineage', '76ac26e1cfee6042e5acf1f430c75470a37a0d89ebb7772b307b9332e0e44905'), '14': ('AssembledQuadMeshProvenance.SphereChainProductMeshCarriesReferenceVertexLineage', '845ce34d4ba2845f6ee01d7c663e3470ce7ee8e3410ef2c616d497687edaa4d6')}
    require(set(expected)==set(map(str,range(1,15))),'manifest log inventory mismatch')
    pkg,prior=root/'package',root/'comparator-tb235'
    download(16016014126,'0c453e97f83c837fa99d78cefc25296923e1e966fd69eab63d5139e14a2cba82',pkg)
    download(16012560252,'454dbc47eae6712e4927826373cb7ecd0ed5da55aed9a8a556c39b344a718d43',prior)
    before[pkg]=package(pkg,'9ebbbc8d3d7b79c35a81ce29302b8fdd0f0a4adc6604461d15c508b3e0a82735',23)
    before[prior]=package(prior,'55e1f61d91d1ee9ecfc12c0eef90ede8bdc4549efe46eeeb8b96c7bc75416e70',42)
    meta=pkg/'metadata'
    require((meta/'source-commit.txt').read_text().strip()==source_sha,'source mismatch')
    require(all((meta/n).read_text().strip()=='0' for n in ('build-exit-code.txt','preflight-exit-code.txt')),'compile/preflight failed')
    require(len(list(meta.glob('source-status-*.txt')))==5 and all(p.stat().st_size==0 for p in meta.glob('source-status-*.txt')),'dirty source')
    require({'runtimeExecution=false','exactArithmeticBackend=GMP'}<=set((meta/'command-boundary.txt').read_text().splitlines()),'compile boundary mismatch')
    require('libgmpxx.so' in (meta/'gmp-evidence.txt').read_text() and 'libgmp.so' in (meta/'gmp-evidence.txt').read_text(),'GMP link mismatch')
    require((meta/'compiled-targets.txt').read_text().splitlines()==['directional_compiled_api_tests'],'target mismatch')
    archive=pkg/'source'/('source-'+source_sha+'.tar.gz')
    verify(archive,'efd1783ae507e170105454696c8d67d5d26c4b018f3d4a1cf4c381087a6d6580')
    extracted=root/'source'
    with tarfile.open(archive) as f:
        require(f.pax_headers.get('comment')==source_sha,'archive commit mismatch')
    extracted.mkdir()
    subprocess.run(['tar', '-xzf', str(archive), '-C', str(extracted)], check=True)
    for base in (extracted,workspace):
        for name,(blob,digest) in {'include/directional/geometry/RegionQuadMeshChain.h': ('7d73a98ba2c427f1253776b1cc56b461e2997395', '448a6dc51f37db7b07090076d0c3f72d2d830af57ba3cbc8d6cfe1cba6b38b19'), 'src/geometry/RegionQuadMeshChain.cpp': ('5ad8edfeb69fa681d7d989b603698ee9590e760b', '669ffa67e196f24bb6d85576bccd9e095a6ea272f9c3f9abdb0f46b14609bde5'), 'tests/SurfaceCellTracingDisplayTests.cpp': ('041d18e689f314ddf8821b1e8fb453d882b6e952', '96d10e98a342927f049afc50dc72c2ed820e8a7be7dd2f59f8ef4f0fb1bdba48')}.items():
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
    verify(binary,'6cc70f9d94659e34cd9b8f4ba9266567e67035030bf2d32e23bb89d7f07624d7')
    deps=subprocess.check_output(['ldd',str(binary)],text=True)
    require('not found' not in deps and 'libgmp.so' in deps and 'libgmpxx.so' in deps,'GMP dependency mismatch')
    (out/'dependencies.txt').write_text(deps)
    prior_state=json.loads((prior/'execution-boundary.json').read_text())
    require(prior_state['artifact']==16009983722 and prior_state['source']=='929a43c0f9c2188d9883f8e0279be79815d5ddaf','TB235 source identity mismatch')
    require(prior_state['planned']==prior_state['executed']==prior_state['passed']==13 and prior_state['postflight'] and prior_state['preflight'] and not prior_state['unexecuted'],'TB235 comparator not complete')
    require(prior_state['normalized_equal']==11 and prior_state['template_equal']==2 and not any(prior_state[k] for k in ('compile','configure','relink','repair','benchmark')), 'TB235 boundary mismatch')
    prior_ledger={str(r['row']):r for r in json.loads((prior/'ledger.json').read_text())}
    require(len(prior_ledger)==13,'comparator ledger inventory mismatch')
    oldname=prior_cases[12]['test']
    oldsuite=oldname.split('.')[0]
    verify(prior/'raw/13.log','e63270c122ca2df490d10426c033095beb06194e4b53aa74c7d278cc106118e5')
    template=(prior/'raw/13.log').read_bytes()
    def template_prediction(name):
        suite=name.split('.')[0]
        data=template.replace(oldname.encode(),name.encode())
        data=re.sub(rb'(?m)^(\[----------\] 1 test from )'+oldsuite.encode()+rb'(?=\s*(?:\(|$))',lambda m:m.group(1)+suite.encode(),data)
        prediction=normalize(data)
        require(len(prediction.splitlines())==346,'template length mismatch')
        return prediction
    for row in ('4','11','12'):
        require(hashlib.sha256(template_prediction(expected[row][0])).hexdigest()==expected[row][1], 'template control mismatch: '+row)
    predictions={}
    for c in cases:
        row,test=c['row'],c['test']
        pinned,normhash=expected[row]
        require(pinned==test,'manifest test mismatch')
        prediction=template_prediction(test) if int(row) == 14 else normalize((prior/'raw'/(row+'.log')).read_bytes())
        require(hashlib.sha256(prediction).hexdigest()==normhash,'predicted log pin mismatch: '+row)
        if int(row) <= 13:
            prev=prior_ledger[row]; raw=prior/'raw'/(row+'.log')
            require(prev['verdict']=='PASS' and prev['exit']==0 and prev['predicted_log_equal'],'comparator not PASS')
            require(all(prev[k]==c[k] for k in ('identity','test','binary')),'TB235 identity mismatch')
            verify(raw,prev['log_sha256'])
            require(prediction==normalize(raw.read_bytes()) and normhash==prev['normalized_sha256'],'inertness control mismatch')
        predictions[row]=prediction
        (out/'predictions'/(row+'.log')).write_bytes(prediction)
    state['preflight']=True
    print('PREFLIGHT 14/14 predictions and 13/13 inherited controls verified; row 14 same-suite template',flush=True)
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
        relation='normalized' if int(row) <= 13 else 'template'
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
    require(state['passed']==14 and state['normalized_equal']==13 and state['template_equal']==1,'slice count mismatch')
    status=0
except Exception as e:
    state['error']=str(e)
    print('STOP',str(e),flush=True)
finally:
    if 'modes' in globals():
        state['postflight']=all(inventory(p)==v and {str(f.relative_to(p)):f.stat().st_mode for f in p.rglob('*') if f.is_file()}==modes[p] for p,v in before.items()) and all(sha(p)==digest for p,digest in frozen.items()) and sha(build)==build_digest and sha(report)==report_digest
    if not state['postflight']:
        status=1
    state['unexecuted']=[r['row'] for r in cases if r['row'] not in {v['row'] for v in rows}] if 'cases' in globals() else list(map(str,range(1,15)))
    (out/'ledger.json').write_text(json.dumps(rows,indent=2)+'\n')
    (out/'execution-boundary.json').write_text(json.dumps(state,indent=2)+'\n')
    (out/'SHA256SUMS').write_text(''.join(h+'  '+p+'\n' for p,h in sorted(inventory(out).items())))
    print(json.dumps(state),flush=True)
raise SystemExit(status)
PY
