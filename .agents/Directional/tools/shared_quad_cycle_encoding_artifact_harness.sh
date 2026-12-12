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
srcsha='b8ad8a3c37945c9e0198778493e87ad9ccc22b5d'
api,co,pr=['directional_'+x+'_tests' for x in ('compiled_api','surface_cell_completion','surface_cell_producer')]
bins=(api,co,pr)
st=dict(artifact=16131864508,source=srcsha,planned=50,executed=0,passed=0,normalized_equal=0,preflight=False,postflight=False,compile=False,configure=False,relink=False,repair=False,benchmark=False)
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
def tpl(b,old,new):
 b=b.replace(old.encode(),new.encode()); return norm(re.sub(rb'(?m)^(\[----------\] 1 test from )'+old.split('.')[0].encode()+rb'(?=\s*(?:\(|$))',lambda m:m.group(1)+new.split('.')[0].encode(),b))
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
 ck(os.environ['GITHUB_REPOSITORY']=='akashskypatel/Directional' and os.environ['TURN_ID']=='M6-CP3-TB-EXEC-241','repo/turn')
 exact=next(g.glob('*CB282*Exact_Manifest.md')); man=next(g.glob('*CB282*Slice_Case_Manifest.tsv')); prev=next(g.glob('*CB281*Slice_Case_Manifest.tsv'))
 fr={exact:'a5d5ad308211908fbd345ad19f708af999f604f9134b9b3bd30794eb792e6ee6',man:'27882bd14825e0529e38def5430e627e58e0ffe436c88d6589728b31570021e2',prev:'bf7ce044ab5091ad2d93bf279cd405aaae81cd95f395b62833bb3df7678ecd11',next(a.glob('*CB282*Exact.diff')):'db389930619af11bc2b870a7ea47cdcad7eb5bbffc6e2a0cae149728df1c7baa'}
 for p,h in fr.items(): v(p,h)
 cs=tsv(man); ck(b''.join(man.read_bytes().splitlines(keepends=True)[:47])==prev.read_bytes(),'prefix')
 ck(len(cs)==50 and [r['row'] for r in cs]==list(map(str,range(1,51))) and len({r['test'] for r in cs})==len({r['identity'] for r in cs})==50,'rows')
 ck(all(r['kind']=='GUARD' and r['expect']=='PASS' and r['asserted_site']=='-' and r['binary'] in bins for r in cs),'case contract')
 pkg=get(16131864508,'c930d2378a520192714a519aeaeb941af78f3ffe41956c8aa4d2d0e4e2bd959c','d29c68a013fd4432bec15a0563545beb817b3637fc366b36c79fa9c6ac050fbd',25,'package')
 prior=get(16123684390,'206daebf3bc1389eab07f4c7d77386f206cae16437595a953eba176992f684be','734c5b225b4b6f6b53f4afdb6f9aab8ae66969a7b99c02c31b4bee7c26f79606',143,'prior240')
 meta=pkg/'metadata'; ck((meta/'source-commit.txt').read_text().strip()==srcsha and all(p.stat().st_size==0 for p in meta.glob('source-status*.txt')) and len(list(meta.glob('source-status*.txt')))==5,'source')
 ck(all((meta/n).read_text().strip()=='0' for n in ('build-exit-code.txt','preflight-exit-code.txt')),'compile exit')
 ck({'runtimeExecution=false','exactArithmeticBackend=GMP'}<=set((meta/'command-boundary.txt').read_text().splitlines()) and set((meta/'compiled-targets.txt').read_text().splitlines())==set(bins),'build')
 ck(all(x in (meta/'gmp-evidence.txt').read_text() for x in ('libgmpxx.so','libgmp.so')),'GMP')
 arc=pkg/'source'/('source-'+srcsha+'.tar.gz'); v(arc,'d410b9b5091d83672357adaf15689dbe29ccaaadd7aa4864c9b6dea5ee697be7')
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
 s=json.loads((prior/'execution-boundary.json').read_text()); ck(s['source']=='e2e35588458a92ec7f4797cd66d672e1d8d0ad2e' and s['artifact']==16122880209 and s['planned']==s['executed']==s['passed']==s['normalized_equal']==46 and s['preflight'] and s['postflight'] and not s['unexecuted'],'TB240 boundary')
 old={str(r['row']):r for r in json.loads((prior/'ledger.json').read_text())}; ck(set(old)==set(map(str,range(1,47))),'prior rows')
 pins={r:(t,h) for r,t,h in re.findall(r'(?m)^\| (\d+) \| \x60([^\x60]+)\x60 \| \x60([a-f0-9]{64})\x60 \|',exact.read_text())}; ck(set(pins)==set(map(str,range(47,51))),'pins')
 for k in ('30','28'):
  r=old[k]; ck(hsh(tpl(rp(prior,r),r['test'],r['test']))==r['normalized_sha256'],'template control '+k)
 pd={}
 for c in cs:
  key=c['row']; n=int(key); t=c['test']
  if n<=46:
   r=old[key]; ck(all(r[k]==c[k] for k in ('row','test','identity','binary')),'TB240 '+key); p=norm(rp(prior,r)); ck(hsh(p)==r['normalized_sha256'],'TB240 hash '+key)
  else:
   r=old['30' if n<=49 else '28']; p=tpl(rp(prior,r),r['test'],t); ck(pins[key]==(t,hsh(p)),'prediction '+key)
  pd[key]=p; (o/'predictions'/(key+'.log')).write_bytes(p)
 st['preflight']=True; print('PREFLIGHT 50/50',flush=True)
 for c in cs:
  key=c['row']; t=c['test']; raw=o/'raw'/(key+'.log'); tm=o/'resources'/(key+'.time.txt'); work=rt/'run'/key; work.mkdir(parents=True)
  cmd=['/usr/bin/time','-v','-o',str(tm),'env','GTEST_FAIL_IF_NO_TEST_SELECTED=1','GTEST_COLOR=no',str(view/'bin'/c['binary']),'--gtest_filter='+t]
  with raw.open('wb') as f:
   proc=sp.Popen(cmd,cwd=work,stdout=f,stderr=sp.STDOUT,start_new_session=True)
   try: code=proc.wait(timeout=600)
   except sp.TimeoutExpired: os.killpg(proc.pid,signal.SIGKILL); proc.wait(); code=124
  dt=raw.read_bytes(); run=re.findall(rb'(?m)^\[ RUN      \] ([^\r\n]+)',dt); ok=re.findall(rb'(?m)^\[       OK \] ([^\r\n]+) \([0-9]+ ms\)\r?$',dt)
  passed=code==0 and run==ok==[t.encode()] and dt.count(b'[  PASSED  ] 1 test.')==1 and b'[  SKIPPED ]' not in dt and b'[  FAILED  ]' not in dt; eq=norm(dt)==pd[key]
  w=rss=None
  if tm.exists():
   for l in tm.read_text().splitlines():
    if 'Elapsed (wall clock) time' in l:
     w=0
     for x in l.rsplit(': ',1)[1].split(':'): w=w*60+float(x)
    if 'Maximum resident set size' in l: rss=int(l.rsplit(': ',1)[1])
  st['executed']+=1; st['passed']+=int(passed); st['normalized_equal']+=int(eq)
  r=dict(row=key,identity=c['identity'],test=t,binary=c['binary'],exit=code,verdict='PASS' if passed else 'RED' if run and code==1 else 'ABNORMAL',normalized_sha256=hsh(norm(dt)),log_sha256=sha(raw),predicted_log_equal=eq,wall_seconds=w,peak_rss_kib=rss)
  if passed and not eq: r['classification']='premise-miss'
  rows.append(r); print(json.dumps(r),flush=True); ck(passed and eq and w is not None and w<=600,'STOP row '+key)
 rc=0 if st['passed']==st['normalized_equal']==50 else 1
except Exception as e: st['error']=str(e); print('STOP',e,flush=True)
finally:
 st['postflight']=bool(bf) and all(inv(p)==v for p,v in bf.items()) and all(sha(p)==h for p,h in fr.items()); st['unexecuted']=[c['row'] for c in cs if c['row'] not in {r['row'] for r in rows}]; (o/'ledger.json').write_text(json.dumps(rows,indent=2)+'\n'); (o/'execution-boundary.json').write_text(json.dumps(st,indent=2)+'\n'); (o/'SHA256SUMS').write_text(''.join(v[0]+'  '+k+'\n' for k,v in sorted(inv(o).items())))
raise SystemExit(rc if st['postflight'] else 1)
PY
