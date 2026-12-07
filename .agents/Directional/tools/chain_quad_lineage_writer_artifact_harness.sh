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
srcsha='a1d497b194e48fc7ce99352ef713dbddc0139c73'
api,co,pr=['directional_'+x+'_tests' for x in ('compiled_api','surface_cell_completion','surface_cell_producer')]
bins=(api,co,pr)
st=dict(artifact=16112373691,source=srcsha,planned=40,executed=0,passed=0,normalized_equal=0,preflight=False,postflight=False,compile=False,configure=False,relink=False,repair=False,benchmark=False)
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
 sp.run(curl+[url+'/zip','-o',str(z)],check=True); v(z,h)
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
 ck(os.environ['GITHUB_REPOSITORY']=='akashskypatel/Directional' and os.environ['TURN_ID']=='M6-CP3-TB-EXEC-239','repo/turn')
 exact=next(g.glob('*CB280*Exact_Manifest.md')); man=next(g.glob('*CB280*Slice_Case_Manifest.tsv')); prev=next(g.glob('*CB279*Slice_Case_Manifest.tsv')); full=next(g.glob('*TB221*Full_Gate_Case_Manifest.tsv'))
 fr={exact:'8b322457bb089ed25ac6119635cc9df2075610bfbf80922fef7ec2b1026574cd',man:'03286eebe1822d8accf5b8e9c2f2b56280754b7767e45ea1bbf94fdafad235bf',prev:'8b5b89072277a0992426e7f3f7895dc4f4525791017d4d45bbc8786fc0a3291b',full:'080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296',next(a.glob('*CB280*Exact.diff')):'f779dc40558967a159e1095e40973e450d86bf13b8b1ad0a626899fa5610052b'}
 for p,h in fr.items(): v(p,h)
 cs=tsv(man); ck(b''.join(man.read_bytes().splitlines(keepends=True)[:29])==prev.read_bytes(),'prefix')
 ck(len(cs)==40 and [r['row'] for r in cs]==list(map(str,range(1,41))) and len({r['test'] for r in cs})==len({r['identity'] for r in cs})==40,'rows')
 ck(all(r['kind']=='GUARD' and r['expect']=='PASS' and r['asserted_site']=='-' and r['binary'] in bins for r in cs),'case contract')
 pkg=get(16112373691,'99ef873a4cb06f73ac3ca82c5c7bcda4edd14f4caf598bbb061febf09e087be1','5cd07d9833f0e1bc6e56723fbdfec7cd5e5c135047985702223ffe1adea7d124',25,'package')
 prior=get(16101434598,'bc0f96b6466d0e7837f50124200ad1128871522fedbd9106f69ce634da3252cd','ff0474b2a25efb316e5eaecdeed814a3128fc2b6748b36d0daaf216a76e8f69c',164,'prior238')
 base=get(15834833236,'3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca','52ef338c7cca62c45716991b59fe4f91fc26150931343ae8e945cb6735be7dae',2276,'prior221')
 meta=pkg/'metadata'; ck((meta/'source-commit.txt').read_text().strip()==srcsha and all(p.stat().st_size==0 for p in meta.glob('source-status*.txt')) and len(list(meta.glob('source-status*.txt')))==5,'source')
 ck(all((meta/n).read_text().strip()=='0' for n in ('build-exit-code.txt','preflight-exit-code.txt')),'compile exit')
 ck({'runtimeExecution=false','exactArithmeticBackend=GMP'}<=set((meta/'command-boundary.txt').read_text().splitlines()) and set((meta/'compiled-targets.txt').read_text().splitlines())==set(bins),'build')
 ck(all(x in (meta/'gmp-evidence.txt').read_text() for x in ('libgmpxx.so','libgmp.so')),'GMP')
 arc=pkg/'source'/('source-'+srcsha+'.tar.gz'); v(arc,'2180214cdf87256e640c538555a315797d2a5045fb9d390d18b32f883060c958')
 src=rt/'source'; src.mkdir()
 with tarfile.open(arc) as f: ck(f.pax_headers.get('comment')==srcsha,'source SHA')
 sp.run(['tar','-xzf',str(arc),'-C',str(src)],check=True)
 for d in ('src','include','tests','benchmarks','cmake'): ck({k:v[0] for k,v in inv(src/d).items()}=={k:v[0] for k,v in inv(ws/d).items()},'src mismatch '+d)
 ck(sha(src/'CMakeLists.txt')==sha(ws/'CMakeLists.txt'),'CMake mismatch')
 for p,h in fr.items(): v(src/p.relative_to(ws),h)
 bf[src]=inv(src); view=rt/'view'; shutil.copytree(pkg/'bin',view/'bin'); shutil.copytree(src/'benchmarks/fixtures',view/'test-data/benchmarks/fixtures'); bf[view]=inv(view)
 for b in bins:
  for p in (pkg/'bin'/b,view/'bin'/b): ck(sha(p)==bf[pkg]["bin/"+b][0] and stat.S_IMODE(p.stat().st_mode)==0o755,'mode '+b)
  dep=sp.check_output(['ldd',str(view/'bin'/b)],text=True); ck('not found' not in dep and 'libgmp.so' in dep and (b==co or 'libgmpxx.so' in dep),'deps '+b); (o/('dependencies-'+b+'.txt')).write_text(dep)
 s=json.loads((prior/'execution-boundary.json').read_text()); ck(s['source']=='81d05f860f41f20756c2e336fe9387b9079720c2' and s['planned']==s['executed']==s['passed']==s['normalized_equal']==53 and s['preflight'] and s['postflight'] and not s['unexecuted'],'TB238 boundary')
 s=json.loads((base/'execution-boundary.json').read_text()); ck(s['source']=='ec0a453d4d223e4d0aaee49515ecf604ded43325' and s['state']['passed']==1134 and s['state']['postflight'],'TB221 boundary')
 old={str(r['row']):r for r in json.loads((prior/'ledger.json').read_text())}; of={r['row']:r for r in tsv(base/'ledger.tsv')}
 pins={r:(t,h) for r,t,h in re.findall(r'(?m)^\| (\d+) \| \x60([^\x60]+)\x60 \| \x60([a-f0-9]{64})\x60 \|',exact.read_text())}; ck(set(pins)=={'13','14'}|set(map(str,range(29,41))),'pins')
 template=rp(prior,old['19']); ck(hsh(tpl(template,old['19']['test'],old['20']['test']))==old['20']['normalized_sha256'],'template control')
 pd={}
 for c in cs:
  key=c['row']; n=int(key); t=c['test']
  if n<=28:
   r=old[key]; ck(all(r[k]==c[k] for k in ('row','test','identity','binary')),'TB238 '+key); p=norm(rp(prior,r)); ck(hsh(p)==r['normalized_sha256'],'TB238 hash')
  elif n<=35: p=tpl(template,old['19']['test'],t)
  else:
   r=of[str((1097,1102,1106,1108,1134)[n-36])]; ck(r['test']==t and r['binary']==c['binary'],'TB221 '+key); p=norm(rp(base,r))
  if key in pins: ck(pins[key]==(t,hsh(p)),'prediction '+key)
  pd[key]=p; (o/'predictions'/(key+'.log')).write_bytes(p)
 st['preflight']=True; print('PREFLIGHT 40/40',flush=True)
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
  rows.append(r); print(json.dumps(r),flush=True); ck(passed and w is not None and w<=600,'STOP row '+key)
 rc=0 if st['normalized_equal']==40 else 1
except Exception as e: st['error']=str(e); print('STOP',e,flush=True)
finally:
 st['postflight']=bool(bf) and all(inv(p)==v for p,v in bf.items()) and all(sha(p)==h for p,h in fr.items()); st['unexecuted']=[c['row'] for c in cs if c['row'] not in {r['row'] for r in rows}]; (o/'ledger.json').write_text(json.dumps(rows,indent=2)+'\n'); (o/'execution-boundary.json').write_text(json.dumps(st,indent=2)+'\n'); (o/'SHA256SUMS').write_text(''.join(v[0]+'  '+k+'\n' for k,v in sorted(inv(o).items())))
raise SystemExit(rc if st['postflight'] else 1)
PY
