#!/usr/bin/env bash
set -euo pipefail
[[ $# == 1 && $1 == --execute ]]
exec > >(tee "$RUNNER_TEMP/$TURN_ID.log") 2>&1
python3 - <<'PY'
import csv,hashlib,json,os,re,shutil,signal,stat,subprocess as sp,tarfile,zipfile
from pathlib import Path
rt=Path(os.environ['RUNNER_TEMP'])/os.environ['TURN_ID']; o=Path(str(rt)+'-result')
for p in (rt,o/'raw',o/'resources',o/'predictions'): p.mkdir(parents=True,exist_ok=True)
ws=Path(os.environ['GITHUB_WORKSPACE']); a=ws/'.agents/Directional'; g=a/'gates'
srcsha='fa450ff09188ea0cfce09688e5450c07d88f1421'
api,co,pr=['directional_'+x+'_tests' for x in ('compiled_api','surface_cell_completion','surface_cell_producer')]
bins=(api,co,pr)
st=dict(artifact=16212067695,source=srcsha,planned=82,executed=0,passed=0,normalized_equal=0,preflight=False,postflight=False,compile=False,configure=False,relink=False,repair=False,benchmark=False)
rows=[]; bf={}; cs=[]; fr={}; rc=1
def ck(ok,msg):
 if not ok: raise RuntimeError(msg)
def hsh(b): return hashlib.sha256(b).hexdigest()
def sha(p):
 with p.open('rb') as f: return hashlib.file_digest(f,'sha256').hexdigest()
def v(p,h): ck(sha(p)==h,'hash '+str(p))
def inv(p): return {str(f.relative_to(p)):(sha(f),f.stat().st_mode) for f in p.rglob('*') if f.is_file()}
def tsv(p):
 with p.open(newline='') as f: return list(csv.DictReader(f,delimiter='\t'))
def norm(b):
 b=b.replace(b'\r\n',b'\n')
 b=re.sub(rb'(?m)^(\[       OK \] [^\n]+) \([0-9]+ ms\)$',rb'\1 (ms)',b)
 return re.sub(rb'(?m)^(\[----------\] 1 test from [^\n]+|\[==========\] 1 test from 1 test suite ran\.) \([0-9]+ ms total\)$',rb'\1 (ms total)',b)
def get(i,h,m,n,name):
 dest=rt/name; z=rt/(name+'.zip'); url='https://api.github.com/repos/'+os.environ['GITHUB_REPOSITORY']+'/actions/artifacts/'+str(i)
 curl=['curl','-fsSL','-H','Authorization: Bearer '+os.environ['GH_TOKEN']]
 d=json.loads(sp.check_output(curl+[url])); ck(d['id']==i and d['digest']=='sha256:'+h and not d['expired'],'artifact')
 sp.run(curl+[url+'/zip','-o',str(z)],check=True); v(z,h); fr[z]=h
 if name=='package':
  with zipfile.ZipFile(z) as f:
   for b in bins: ck(f.getinfo('bin/'+b).external_attr>>16==0o100755,'archive mode '+b)
 dest.mkdir(); sp.run(['unzip','-q',str(z),'-d',str(dest)],check=True)
 v(dest/'SHA256SUMS',m); exp={}
 for line in (dest/'SHA256SUMS').read_text().splitlines():
  h,p=line.split('  ',1); p=str(Path(p)); ck(p not in exp and not Path(p).is_absolute() and '..' not in Path(p).parts,'manifest'); exp[p]=h
 act=inv(dest); ck(len(exp)==n and {k:v[0] for k,v in act.items() if k!='SHA256SUMS'}==exp,'inventory '+name); bf[dest]=act
 print('VERIFIED',i,n,flush=True); return dest
def rp(p,r):
 f=p/'raw'/(str(r['row'])+'.log'); v(f,r['log_sha256']); ck(str(r['exit'])=='0' and r['verdict']=='PASS','prior nonpass'); return f.read_bytes()
try:
 ck(os.environ['GITHUB_REPOSITORY']=='akashskypatel/Directional' and os.environ['TURN_ID']=='M6-CP3-TB-EXEC-247','repo/turn')
 exact=next(g.glob('*CB288*Exact_Manifest.md')); man=next(g.glob('*CB288*Slice_Case_Manifest.tsv')); prev=next(g.glob('*CB287*Slice_Case_Manifest.tsv'))
 fr={exact:'7f62862af3d2b54149a7d8b23a2067916fd8774f8bc20ce630a70496abaae9cd',man:'c7268330e5cc112137a9fa09e149ec8d4d5a791b163302530051a403b72356e0',prev:'fdd4cd1afba0e26b8b49214ec9bb9b851b3eb7fd4ad89660fe4f79968c80b984',next(a.glob('*CB288*Exact.diff')):'ccc4db3bdfd36c429aea724b08373b0fbf063ddc96a58420ab33ba133f2bd1c1'}
 for p,h in fr.items(): v(p,h)
 cs=tsv(man); ck(b''.join(man.read_bytes().splitlines(keepends=True)[:82])==prev.read_bytes(),'prefix')
 ck(len(cs)==82 and [r['row'] for r in cs]==list(map(str,range(1,83))) and len({r['test'] for r in cs})==len({r['identity'] for r in cs})==82,'rows')
 ck(all(r['kind']=='GUARD' and r['expect']=='PASS' and r['asserted_site']=='-' and r['binary'] in bins for r in cs),'case contract')
 pkg=get(16212067695,'2885b887d380b85c980f76e5cae8d9c4d6d9d84d3ac052647ee47a0d2aeb558f','bf5b015803276a75daadb0b6810d751e7e70adb8e5f23055867364ef2c3883cc',25,'package')
 prior=get(16200776788,'8164dd15a24d373007dffe71b7e23a337c5cbe58c8f74bbaaf930690d4291bbe','7c70c5e9ced56214cea0068d33b632a888d38e8b73c36e8144153bd7fc40aaf6',248,'prior246')
 meta=pkg/'metadata'; ck((meta/'source-commit.txt').read_text().strip()==srcsha and all(p.stat().st_size==0 for p in meta.glob('source-status*.txt')) and len(list(meta.glob('source-status*.txt')))==5,'source')
 ck(all((meta/n).read_text().strip()=='0' for n in ('build-exit-code.txt','preflight-exit-code.txt')),'compile exit')
 ck({'runtimeExecution=false','exactArithmeticBackend=GMP'}<=set((meta/'command-boundary.txt').read_text().splitlines()) and set((meta/'compiled-targets.txt').read_text().splitlines())==set(bins),'build')
 ck(all(x in (meta/'gmp-evidence.txt').read_text() for x in ('libgmpxx.so','libgmp.so')),'GMP')
 arc=pkg/'source'/('source-'+srcsha+'.tar.gz'); v(arc,'0e8e928359833e3bfc41e471846099f8a580cb6394e4b636f065b08c4043ede5')
 src=rt/'source'; src.mkdir()
 with tarfile.open(arc) as f: ck(f.pax_headers.get('comment')==srcsha,'source SHA')
 sp.run(['tar','-xzf',str(arc),'-C',str(src)],check=True)
 for d in ('src','include','tests','benchmarks','cmake'): ck({k:v[0] for k,v in inv(src/d).items()}=={k:v[0] for k,v in inv(ws/d).items()},'src mismatch '+d)
 ck(sha(src/'CMakeLists.txt')==sha(ws/'CMakeLists.txt'),'CMake mismatch')
 for p,h in fr.items():
  if p.is_relative_to(ws): v(src/p.relative_to(ws),h)
 bf[src]=inv(src); view=rt/'view'; shutil.copytree(pkg/'bin',view/'bin'); shutil.copytree(src/'benchmarks/fixtures',view/'test-data/benchmarks/fixtures'); bf[view]=inv(view)
 for b in bins:
  for p in (pkg/'bin'/b,view/'bin'/b): ck(sha(p)==bf[pkg]["bin/"+b][0] and stat.S_IMODE(p.stat().st_mode)==0o755,'mode '+b)
  dep=sp.check_output(['ldd',str(view/'bin'/b)],text=True); ck('not found' not in dep and 'libgmp.so' in dep and (b==co or 'libgmpxx.so' in dep),'deps '+b); (o/('dependencies-'+b+'.txt')).write_text(dep)
 s=json.loads((prior/'execution-boundary.json').read_text()); ck(s['source']=='656393435c28849af5706f75a27fc9a404e399fe' and s['artifact']==16197377154 and s['planned']==s['executed']==s['passed']==s['normalized_equal']==81 and s['preflight'] and s['postflight'] and not s['unexecuted'],'TB246 boundary')
 old={str(r['row']):r for r in json.loads((prior/'ledger.json').read_text())}; ck(set(old)==set(map(str,range(1,82))),'prior rows')
 pd={}
 for c in cs[:81]:
  key=c['row']; r=old[key]; ck(all(r[k]==c[k] for k in ('row','test','identity','binary')),'TB246 '+key)
  p=norm(rp(prior,r)); ck(hsh(p)==r['normalized_sha256'] and r['predicted_log_equal'] is True,'TB246 hash '+key)
  pd[key]=p; (o/'predictions'/(key+'.log')).write_bytes(p)
 ck(cs[-1]['test']=='RegionQuadMeshChainIsolationSheets.TorusMultiSheetRegionIsDeclinedBeforeAnySheetIsRead' and cs[-1]['binary']==pr,'row 82 authority')
 st['preflight']=True; print('PREFLIGHT 82 rows; 81 inherited predictions; row 82 unpredicted',flush=True)
 for c in cs:
  key=c['row']; t=c['test']; raw=o/'raw'/(key+'.log'); tm=o/'resources'/(key+'.time.txt'); work=rt/'run'/key; work.mkdir(parents=True)
  cmd=['/usr/bin/time','-v','-o',str(tm),'env','GTEST_FAIL_IF_NO_TEST_SELECTED=1','GTEST_COLOR=no',str(view/'bin'/c['binary']),'--gtest_filter='+t]
  with raw.open('wb') as f:
   proc=sp.Popen(cmd,cwd=work,stdout=f,stderr=sp.STDOUT,start_new_session=True)
   try: code=proc.wait(timeout=600)
   except sp.TimeoutExpired: os.killpg(proc.pid,signal.SIGKILL); proc.wait(); code=124
  dt=raw.read_bytes(); run=re.findall(rb'(?m)^\[ RUN      \] ([^\r\n]+)',dt); ok=re.findall(rb'(?m)^\[       OK \] ([^\r\n]+) \([0-9]+ ms\)\r?$',dt)
  passed=code==0 and run==ok==[t.encode()] and dt.count(b'[  PASSED  ] 1 test.')==1 and b'[  SKIPPED ]' not in dt and b'[  FAILED  ]' not in dt; eq=norm(dt)==pd[key] if key in pd else None
  w=rss=None
  if tm.exists():
   for l in tm.read_text().splitlines():
    if 'Elapsed (wall clock) time' in l:
     w=0
     for x in l.rsplit(': ',1)[1].split(':'): w=w*60+float(x)
    if 'Maximum resident set size' in l: rss=int(l.rsplit(': ',1)[1])
  st['executed']+=1; st['passed']+=int(passed); st['normalized_equal']+=int(eq is True)
  r=dict(row=key,identity=c['identity'],test=t,binary=c['binary'],exit=code,verdict='PASS' if passed else 'RED' if run and code==1 else 'ABNORMAL',normalized_sha256=hsh(norm(dt)),log_sha256=sha(raw),predicted_log_equal=eq,wall_seconds=w,peak_rss_kib=rss)
  if passed and eq is False: r['classification']='inherited-log-mismatch'
  if key=='82':
   receipt=re.findall(rb'(?m)^ISOLATION_SHEET_CHAIN_RECEIPT [^\r\n]+',dt)
   r['observed_receipt']=[line.decode('utf-8') for line in receipt]
   r['prediction']='none'
  rows.append(r); print(json.dumps(r),flush=True)
  ck(passed and eq is not False and w is not None and w<=600 and rss is not None,'STOP row '+key)
  if key=='82': ck(len(receipt)==1,'STOP row 82 missing or duplicate receipt')
 rc=0 if st['passed']==82 and st['normalized_equal']==81 else 1
except Exception as e: st['error']=str(e); print('STOP',e,flush=True)
finally:
 st['postflight']=bool(bf) and all(inv(p)==v for p,v in bf.items()) and all(sha(p)==h for p,h in fr.items()); st['unexecuted']=[c['row'] for c in cs if c['row'] not in {r['row'] for r in rows}]; (o/'ledger.json').write_text(json.dumps(rows,indent=2)+'\n'); (o/'execution-boundary.json').write_text(json.dumps(st,indent=2)+'\n'); (o/'SHA256SUMS').write_text(''.join(v[0]+'  '+k+'\n' for k,v in sorted(inv(o).items())))
raise SystemExit(rc if st['postflight'] else 1)
PY
