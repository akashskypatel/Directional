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
source_sha = '20987919f41efe0ad2ce9ad28b3ee4a140141dfb'
workspace = Path(os.environ['GITHUB_WORKSPACE'])
gates = workspace / '.agents/Directional/gates'
state = dict(artifact=16085846467, source=source_sha, comparator=16017406458, template=15946492790,
             planned=18, executed=0, passed=0,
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
    if i == 16085846467:
        with zipfile.ZipFile(z) as archive:
            for name in ('directional_compiled_api_tests', 'directional_surface_cell_producer_tests'):
                mode = archive.getinfo('bin/' + name).external_attr >> 16
                require(mode == 0o100755, 'archived executable mode mismatch: ' + name)
                print('ARCHIVED MODE', name, oct(mode), flush=True)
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
    manifest=workspace/'.agents/Directional'/'gates/Architecture_M6_CP3_CB278_TB237_Quad_Lineage_Schema_Slice_Case_Manifest.tsv'
    exact=workspace/'.agents/Directional'/'gates/Architecture_M6_CP3_CB278_TB237_Quad_Lineage_Schema_Exact_Manifest.md'
    prior_manifest=workspace/'.agents/Directional'/'gates/Architecture_M6_CP3_CB277_TB236_Chain_Vertex_Lineage_Producer_Slice_Case_Manifest.tsv'
    build=workspace/'.agents/Directional'/'Architecture_M6_CP3_CB278_P13_Quad_Lineage_Schema_Code_Build_Record_20261207.md'
    build_digest='b31624b25b30c60699881a0ea48ee7c75b36c5b101b8cb3c722cb04a864f44a9'
    report=workspace/'.agents/Directional'/'Architecture_M6_CP3_TB236_Chain_Vertex_Lineage_Producer_Slice_Execution_Report_20261207.md'
    report_digest='aa4c0d3ad58d99713e0c02399468eb8f9cc93573fd42362900092482162d0934'
    frozen={workspace/'.agents/Directional'/p: digest for p,digest in {'gates/Architecture_M6_CP3_CB278_TB237_Quad_Lineage_Schema_Slice_Case_Manifest.tsv': 'ecab2f826be131687c969d680c8092f9efc84a9656cc33ea8f3d9760aec339ef', 'gates/Architecture_M6_CP3_CB278_TB237_Quad_Lineage_Schema_Exact_Manifest.md': '3280eb381e162443b2e5f6a93dbe367c4415298ba3ca3eb733876863f4cbb075', 'gates/Architecture_M6_CP3_CB277_TB236_Chain_Vertex_Lineage_Producer_Slice_Case_Manifest.tsv': '9ddbf81fcd156d855ce45910a15db7282ad151b205c187480385443e1f46182a', 'Architecture_M6_CP3_DEFN_P13_Quad_Lineage_Schema_20261207.md': 'c4b9e545106366fb331af3a73966d0dc5231625357557682b816454b4bab2688', 'Architecture_M6_CP3_CB278_P13_Quad_Lineage_Schema_Exact.diff': '2e2a465a63e0941e695d547abe42a2cce76c91233058b787419cadcf43af546f'}.items()}
    verify(build,build_digest)
    verify(report,report_digest)
    for p,digest in frozen.items():
        verify(p,digest)
    require(manifest.read_bytes().splitlines(keepends=True)[:-4] == prior_manifest.read_bytes().splitlines(keepends=True), 'inherited TSV bytes differ')
    cases,prior_cases=tsv(manifest),tsv(prior_manifest)
    require(len(cases)==18 and len({r['test'] for r in cases})==18 and len({r['identity'] for r in cases})==18,'case inventory mismatch')
    require([int(r['row']) for r in cases]==list(range(1,19)) and cases[:14]==prior_cases,'row inventory mismatch')
    for c in cases:
        binary_name='directional_compiled_api_tests' if int(c['row']) <= 17 else 'directional_surface_cell_producer_tests'
        require((c['kind'],c['expect'],c['asserted_site'],c['binary'])==('GUARD','PASS','-',binary_name),'unexpected registration')
    expected={'1': ('RegionQuadMeshChain.SphereChainVertexChartSetsPassTheOwnerCheck', '4ca8b5312f8a7a477f18034d330026e34746be0415f4512caeae8151618fcc8e'), '2': ('RegionQuadMeshChain.SphereChainVertexChartSetWithANonIncidentChartIsRefused', '774895c2b0e292de1a3dfd631f032119df844c809d5bad8e613d8b521c9af6c1'), '3': ('RegionQuadMeshChain.SphereChainChartAuthorityPassVisitsEveryVertexRecordPerQuad', '1a4b602432a5ff0fd23923ca25ffdc6c91a1ffb8c26284e585930b91bed23e65'), '4': ('RegionQuadMeshChain.SphereChainOwnerCheckBuildsOneChartGraphPerVertex', 'f48ea13f56d7a08c9593785cf147c6c829e054835c5c3bfc585b23c3d527323e'), '5': ('RegionQuadMeshChain.SphereChainPreparedChartAuthorityResolvesEveryQuadAsThePerCallPass', 'ecca27ff3e13df4c9541e62b9e13e4bb4eb48fb0054e0b23bf234cd8181ca42a'), '6': ('RegionQuadMeshChain.SphereChainPreparedChartAuthorityRefusesAsThePerCallPass', '0fb8b1ade6b55a4515e1519e990635f71e4076c502039c22e7e06f07fce246f2'), '7': ('RegionQuadMeshChain.ChartAuthorityTalliesAreInactiveOutsideScopedOptIn', 'd8790bbc4085b6847f1598353ee7b08549d6d3d1e5e5cb449d0631a12345742a'), '8': ('RegionQuadMeshChain.SphereChainValidatorPreparesAuthorityOnceWithScopedTally', 'a373cf85ed505cf931fb4c50ba99ba85063a96e18c47c3e1f9408cf8ae854500'), '9': ('RegionQuadMeshChain.SphereChainOwnerCheckWithASharedChartGraphMatchesThePerCallCheck', '4375977e6f9e4662b015a56a050a00d6ac0673144bc11357ae5befc711e1446b'), '10': ('RegionQuadMeshChain.SphereChainSharedChartGraphOwnerCheckRefusesANonIncidentChart', '8ec3f37921f831d06a375e50f28b1ef473549eb96f7b735602f73537f0ea8333'), '11': ('RegionQuadMeshChain.SphereChainOwnerCheckIgnoresAWrongBindingChartGraph', 'b8d37865613f5247bfefb425d1b586a6303842f52c3ce2ef7620ea47bbfaec1f'), '12': ('AssembledQuadMeshProvenance.SphereChainMeshFailsTheCompletedOutputLineageGate', '3795e61b907c2d9c3c66dfd8570bcfe5407c52f143cd784f5e52b69fa728664d'), '13': ('AssembledQuadMeshProvenance.SphereChainLineageGateReadsVertexThenQuadLineage', '76ac26e1cfee6042e5acf1f430c75470a37a0d89ebb7772b307b9332e0e44905'), '14': ('AssembledQuadMeshProvenance.SphereChainProductMeshCarriesReferenceVertexLineage', '845ce34d4ba2845f6ee01d7c663e3470ce7ee8e3410ef2c616d497687edaa4d6'), '15': ('AssembledQuadMeshProvenance.CompletionDigestOfFaceLineageWithoutRegionIsUnchanged', 'a898c690b035b884c9da7b3f1b153c3341491127f33c70781c886fcf78bdd9ca'), '16': ('AssembledQuadMeshProvenance.CompletionDigestSeparatesFaceLineageRegions', '07271d06b24d09062ab9471e8482173f82e3400b0811de64e6d34cacd3bd9213'), '17': ('AssembledQuadMeshProvenance.CertifiedRegionAssemblyBackendIsAppendedWithItsName', '9ac97f1db143bfa0d5be8b648c5d303ed3ba2865c31d73d493ce3370df193def'), '18': ('SurfaceCellTransitionQuotient.SemanticDigestDetectsFaceLineageRegion', '12b109ab377fb4915edd2393b6cb5bc19b8bad09adb2f3142629ab92e9966722')}
    require(set(expected)==set(map(str,range(1,19))),'manifest log inventory mismatch')
    pkg,prior,silent=root/'package',root/'comparator-tb236',root/'template-tb227'
    download(16085846467,'6ece66397562277ddd753da2e35f21ce74047d5026771be3c00c74fe1c4823c4',pkg)
    download(16017406458,'c305e122610de0223a9b00007a336cf72b9b1c2244dbf6983cea8e7273f745d9',prior)
    download(15946492790,'322805036cf76a0762b14a01798a6be83b8636eb179e47b6f5da82195a10cbcf',silent)
    before[pkg]=package(pkg,'6cc7388ede00683ed6d8a4d8a74e988d704c03ecea0b8e97687859019feb5688',24)
    before[prior]=package(prior,'0a36c877710fc833f433d94bc4161f11b0fce6e05e3c5fa5f054fbe132b2b4ee',45)
    before[silent]=package(silent,'38abfa09eea0800a5a1a0ec0db973c08ccbb41854164bd5abec5c2efe40a8106',99)
    meta=pkg/'metadata'
    require((meta/'source-commit.txt').read_text().strip()==source_sha,'source mismatch')
    require(all((meta/n).read_text().strip()=='0' for n in ('build-exit-code.txt','preflight-exit-code.txt')),'compile/preflight failed')
    require(len(list(meta.glob('source-status-*.txt')))==5 and all(p.stat().st_size==0 for p in meta.glob('source-status-*.txt')),'dirty source')
    require({'runtimeExecution=false','exactArithmeticBackend=GMP'}<=set((meta/'command-boundary.txt').read_text().splitlines()),'compile boundary mismatch')
    require('libgmpxx.so' in (meta/'gmp-evidence.txt').read_text() and 'libgmp.so' in (meta/'gmp-evidence.txt').read_text(),'GMP link mismatch')
    require((meta/'compiled-targets.txt').read_text().splitlines()==['directional_compiled_api_tests','directional_surface_cell_producer_tests'],'target mismatch')
    archive=pkg/'source'/('source-'+source_sha+'.tar.gz')
    verify(archive,'ecb7c09d99312a73bd3c561cfc38a695dc8afac71a3ec3fb01f619fa1db16aad')
    extracted=root/'source'
    with tarfile.open(archive) as f:
        require(f.pax_headers.get('comment')==source_sha,'archive commit mismatch')
    extracted.mkdir()
    subprocess.run(['tar', '-xzf', str(archive), '-C', str(extracted)], check=True)
    for base in (extracted,workspace):
        for name,(blob,digest) in {'include/directional/geometry/PureQuadCompletion.h': ('f8280ad51fc68bc6e44355ffa2bc7fb0d34718eb', 'f89caec41e3131219c392acf6cf6ab7ed72621138346b782f5b9c638352ddcce'), 'src/bench/BenchmarkQuality.cpp': ('5b034caf547b8a0d03ed2476b5affe09deffd5d4', 'd4fe258cf22f9135d2f22b80a571ecefd26b426687c2c9adf243f3159865a066'), 'src/geometry/PatchDescriptor.cpp': ('0d579f2f8495cf3e9db5f348e9b2a2233679958d', '80d385069c2b920a63d47bd3e511e96fa97c1d36abe89d2a7351d267009f1f68'), 'src/pipeline/RemeshPipeline.cpp': ('bf9d6d1a9e1db551cdac79dbc4c8ec1447a5706b', 'e6cabf2abd520fa00dcf5adfa14283538fee1fc917c9d7f7e587ff97235da033'), 'tests/SurfaceCellTracingDisplayTests.cpp': ('ef5559e4387542456ea8a8c1720005070c934e61', 'b70367106a109334fa6d92a0995664e5f5a20f51dcc4930de587655ca74c02f0'), 'tests/SurfaceCellTransitionQuotientTests.cpp': ('2c82ecb93b5020952713f1cb5900b12004f699d7', '57ed1fd4bd7e06e28299f79d208d522296b72f01ce9c7c00667bf42ba5039565')}.items():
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
    binaries={'directional_compiled_api_tests':'6c0fef3aed208ec743029cc6849a19263eb285f764cedd8e16f658c98a867b48',
              'directional_surface_cell_producer_tests':'25a21d8b97b6d974f32facacc391e57cc496563d6af8d925518e7eaab97b73ea'}
    require({p.name for p in (pkg/'bin').iterdir()}==set(binaries),'unexpected executable inventory')
    deps=[]
    for name,digest in binaries.items():
        binary=view/'bin'/name
        for p in (binary,pkg/'bin'/name):
            require(stat.S_IMODE(p.stat().st_mode)==0o755 and os.access(p,os.X_OK),'executable mode mismatch: '+name)
            verify(p,digest)
        dependency=subprocess.check_output(['ldd',str(binary)],text=True)
        require('not found' not in dependency and 'libgmp.so' in dependency and 'libgmpxx.so' in dependency,'GMP dependency mismatch: '+name)
        deps.append(name+'\n'+dependency)
    (out/'dependencies.txt').write_text('\n'.join(deps))
    prior_state=json.loads((prior/'execution-boundary.json').read_text())
    require(prior_state['artifact']==16016014126 and prior_state['source']=='235a494582e4a41b65f69acdd9b7f68a41a3f0e1','TB236 source identity mismatch')
    require(prior_state['planned']==prior_state['executed']==prior_state['passed']==14 and prior_state['postflight'] and prior_state['preflight'] and not prior_state['unexecuted'],'TB236 comparator not complete')
    require(prior_state['normalized_equal']==13 and prior_state['template_equal']==1 and not any(prior_state[k] for k in ('compile','configure','relink','repair','benchmark')), 'TB236 boundary mismatch')
    prior_ledger={str(r['row']):r for r in json.loads((prior/'ledger.json').read_text())}
    require(len(prior_ledger)==14,'comparator ledger inventory mismatch')
    template_state=json.loads((silent/'execution-boundary.json').read_text())
    require(template_state['artifact']==15915406645 and template_state['source']=='0b8d2fe6639bf9dcf82a1a7fb16645f0bc1dbc5c' and template_state['planned']==template_state['passed']==32 and template_state['preflight'] and template_state['postflight'] and not template_state['unexecuted'],'TB227 template authority mismatch')
    template_row=json.loads((silent/'ledger.json').read_text())[0]
    oldname='RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift'
    require(template_row['row']=='1' and template_row['test']==oldname and template_row['binary']=='directional_compiled_api_tests' and template_row['exit']==0 and template_row['verdict']=='PASS','template row identity mismatch')
    template=(silent/'raw/1.log').read_bytes()
    verify(silent/'raw/1.log',template_row['log_sha256'])
    require(hashlib.sha256(normalize(template)).hexdigest()==template_row['normalized_sha256'],'template row hash mismatch')
    def template_prediction(data, oldname, name):
        suite=name.split('.')[0]
        oldsuite=oldname.split('.')[0]
        data=data.replace(oldname.encode(),name.encode())
        data=re.sub(rb'(?m)^(\[----------\] 1 test from )'+oldsuite.encode()+rb'(?=\s*(?:\(|$))',lambda m:m.group(1)+suite.encode(),data)
        return normalize(data)
    rich=(prior/'raw/14.log').read_bytes()
    for row in ('14','13','4'):
        require(hashlib.sha256(template_prediction(rich,expected['14'][0],expected[row][0])).hexdigest()==expected[row][1],'template control mismatch: '+row)
    lines=rich.splitlines(keepends=True)
    start=next(i for i,line in enumerate(lines) if line.startswith(b'[ RUN      ] '))
    end=next(i for i,line in enumerate(lines) if line.startswith(b'[       OK ] '))
    quiet=b''.join(lines[:start+1]+lines[end:])
    predictions={}
    for c in cases:
        row,test=c['row'],c['test']
        pinned,normhash=expected[row]
        require(pinned==test,'manifest test mismatch')
        if int(row)<=14:
            prev=prior_ledger[row]; raw=prior/'raw'/(row+'.log')
            require(prev['verdict']=='PASS' and prev['exit']==0 and prev['predicted_log_equal'],'comparator not PASS')
            require(all(prev[k]==c[k] for k in ('identity','test','binary')),'TB236 identity mismatch')
            verify(raw,prev['log_sha256'])
            prediction=normalize(raw.read_bytes())
            require(normhash==prev['normalized_sha256'],'inertness control mismatch')
        else:
            prediction=template_prediction(template,oldname,test)
            require(prediction==template_prediction(quiet,expected['14'][0],test),'silent template cross-check mismatch: '+row)
        require(hashlib.sha256(prediction).hexdigest()==normhash,'predicted log pin mismatch: '+row)
        predictions[row]=prediction
        (out/'predictions'/(row+'.log')).write_bytes(prediction)
    state['preflight']=True
    print('PREFLIGHT 18/18 predictions and 14/14 inherited controls verified; rows 15–18 silent template',flush=True)
    for c in cases:
        row,test=c['row'],c['test']
        binary=view/'bin'/c['binary']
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
        relation='normalized' if int(row) <= 14 else 'template'
        result['equality']=relation if valid else 'different'
        state[relation+'_equal']+=int(valid)
        result['predicted_log_equal']=valid
        if timing.exists():
            rss=re.search(r'Maximum resident set size \(kbytes\): (\d+)',timing.read_text())
            result['peak_rss_kib']=int(rss.group(1)) if rss else None
        if row=='18' and good and not valid:
            result['classification']='framing-premise-miss'
        rows.append(result)
        print(json.dumps(result),flush=True)
        require(good and valid and result['wall_seconds'] is not None and result['wall_seconds']<=600,'STOP row '+row)
        state['passed']+=1
    require(state['passed']==18 and state['normalized_equal']==14 and state['template_equal']==4,'slice count mismatch')
    status=0
except Exception as e:
    state['error']=str(e)
    print('STOP',str(e),flush=True)
finally:
    if 'modes' in globals():
        state['postflight']=all(inventory(p)==v and {str(f.relative_to(p)):f.stat().st_mode for f in p.rglob('*') if f.is_file()}==modes[p] for p,v in before.items()) and all(sha(p)==digest for p,digest in frozen.items()) and sha(build)==build_digest and sha(report)==report_digest
    if not state['postflight']:
        status=1
    state['unexecuted']=[r['row'] for r in cases if r['row'] not in {v['row'] for v in rows}] if 'cases' in globals() else list(map(str,range(1,19)))
    (out/'ledger.json').write_text(json.dumps(rows,indent=2)+'\n')
    (out/'execution-boundary.json').write_text(json.dumps(state,indent=2)+'\n')
    (out/'SHA256SUMS').write_text(''.join(h+'  '+p+'\n' for p,h in sorted(inventory(out).items())))
    print(json.dumps(state),flush=True)
raise SystemExit(status)
PY
