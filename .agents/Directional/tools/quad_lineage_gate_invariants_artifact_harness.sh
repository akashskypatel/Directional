#!/usr/bin/env bash
set -euo pipefail
[[ $# == 1 && $1 == --execute ]]
exec > >(tee "$RUNNER_TEMP/$TURN_ID.log") 2>&1
python3 - <<'PY'
import csv, hashlib, json, os, re, shutil, signal, stat, subprocess as sp, tarfile, zipfile
from pathlib import Path
rt=Path(os.environ['RUNNER_TEMP'])/os.environ['TURN_ID']; o=Path(str(rt)+'-result')
for p in (rt,o/'raw',o/'resources',o/'predictions'): p.mkdir(parents=True,exist_ok=True)
ws=Path(os.environ['GITHUB_WORKSPACE']); a=ws/'.agents/Directional'; g=a/'gates'
srcsha='81d05f860f41f20756c2e336fe9387b9079720c2'
api,co,pr=['directional_'+x+'_tests' for x in ('compiled_api','surface_cell_completion','surface_cell_producer')]
bins=(api,co,pr)
st=dict(artifact=16099306742,source=srcsha,planned=53,executed=0,passed=0,normalized_equal=0,preflight=False,postflight=False,compile=False,configure=False,relink=False,repair=False,benchmark=False)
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
 if i==16099306742:
  with zipfile.ZipFile(z) as f:
   for b in bins: ck(f.getinfo('bin/'+b).external_attr>>16==0o100755,'archive mode '+b)
 dest.mkdir(); sp.run(['unzip','-q',str(z),'-d',str(dest)],check=True)
 v(dest/'SHA256SUMS',m); exp={}
 for line in (dest/'SHA256SUMS').read_text().splitlines():
  h,p=line.split('  ',1); p=str(Path(p)); ck(p not in exp and not Path(p).is_absolute() and '..' not in Path(p).parts,'manifest'); exp[p]=h
 act=inv(dest); ck(len(exp)==n and {k:v[0] for k,v in act.items() if k!='SHA256SUMS'}==exp,'inventory '+name); bf[dest]=act
 print('VERIFIED',i,n); return dest

def rp(p,r):
 f=p/'raw'/(str(r['row'])+'.log'); v(f,r['log_sha256']); ck(str(r['exit'])=='0' and r['verdict']=='PASS','prior nonpass'); return norm(f.read_bytes())
try:
 ck(os.environ['GITHUB_REPOSITORY']=='akashskypatel/Directional','repo')
 exact=next(g.glob('*CB279*Exact_Manifest.md')); man=next(g.glob('*CB279*Slice_Case_Manifest.tsv')); prev=next(g.glob('*CB278*Slice_Case_Manifest.tsv')); full=next(g.glob('*TB221*Full_Gate_Case_Manifest.tsv'))
 fr={exact:'68ce67cd66d537c43fa9fe3104665b5add215a802df4fe7908e29dc1d28165d5',man:'8b5b89072277a0992426e7f3f7895dc4f4525791017d4d45bbc8786fc0a3291b',prev:'ecab2f826be131687c969d680c8092f9efc84a9656cc33ea8f3d9760aec339ef',full:'080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296',next(a.glob('*CB279*Exact.diff')):'7c8d8e89a58e70aaadd1ce672145d85c6dbc0ebd7bc4a6b047427106e64a80ff'}
 for p,h in fr.items(): v(p,h)
 ck(b''.join(man.read_bytes().splitlines(keepends=True)[:19])==prev.read_bytes(),'prefix'); cs=tsv(man); gs=[r for r in tsv(full) if r['test'].startswith('PatchDescriptorMilestoneE.') and r['binary']==co]; ck(len(gs)==25 and len(cs)==28 and [r['row'] for r in cs]==list(map(str,range(1,29))),'rows')
 pkg=get(16099306742,'791f7c77e3bd0fb25ec381793d5d66c3a1133f6392ea2775df3269405ca9c499','ecabc68708ec7515360b068d4d654afd57ba7972083f67e5c86af12d22640db4',25,'package')
 p237=get(16089542446,'2e75d95a05152551698f69e82376f0b2ba0e0a11a0fc1182f487420f42634b5a','2f485dd7c0795486acc3259d848f2ceb736c4911ff752f0d7e79e24ccc55d694',57,'prior237')
 base=get(15834833236,'3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca','52ef338c7cca62c45716991b59fe4f91fc26150931343ae8e945cb6735be7dae',2276,'prior221')
 p227=get(15946492790,'322805036cf76a0762b14a01798a6be83b8636eb179e47b6f5da82195a10cbcf','38abfa09eea0800a5a1a0ec0db973c08ccbb41854164bd5abec5c2efe40a8106',99,'prior227')
 meta=pkg/'metadata'; ck((meta/'source-commit.txt').read_text().strip()==srcsha and all(p.stat().st_size==0 for p in meta.glob('source-status*.txt')) and len(list(meta.glob('source-status*.txt')))==5,'source')
 ck('runtimeExecution=false' in (meta/'command-boundary.txt').read_text() and set((meta/'compiled-targets.txt').read_text().splitlines())==set(bins),'build')
 ck(all(x in (meta/'gmp-evidence.txt').read_text() for x in ('libgmpxx.so','libgmp.so')),'GMP')
 arc=pkg/'source'/('source-'+srcsha+'.tar.gz'); src=rt/'source'; src.mkdir()
 with tarfile.open(arc) as f: ck(f.pax_headers.get('comment')==srcsha,'source SHA')
 sp.run(['tar','-xzf',str(arc),'-C',str(src)],check=True)
 for d in ('src','include','tests','benchmarks','cmake'): ck({k:v[0] for k,v in inv(src/d).items()}=={k:v[0] for k,v in inv(ws/d).items()},'src mismatch '+d)
 ck(sha(src/'CMakeLists.txt')==sha(ws/'CMakeLists.txt'),'CMake mismatch')
 for p,h in fr.items(): v(src/p.relative_to(ws),h)
 bf[src]=inv(src); view=rt/'view'; shutil.copytree(pkg/'bin',view/'bin'); shutil.copytree(src/'benchmarks/fixtures',view/'test-data/benchmarks/fixtures'); bf[view]=inv(view)
 for b in bins:
  for p in (pkg/'bin'/b,view/'bin'/b): ck(sha(p)==bf[pkg]["bin/"+b][0] and stat.S_IMODE(p.stat().st_mode)==0o755,'mode '+b)
  dep=sp.check_output(['ldd',str(view/'bin'/b)],text=True); ck('not found' not in dep and 'libgmp.so' in dep and (b==co or 'libgmpxx.so' in dep),'deps '+b); (o/('dependencies-'+b+'.txt')).write_text(dep)
 old={str(r['row']):r for r in json.loads((p237/'ledger.json').read_text())}; of={r['row']:r for r in tsv(base/'ledger.tsv')}; q=json.loads((p227/'ledger.json').read_text())[0]; rawq=rp(p227,q)
 s=json.loads((p237/'execution-boundary.json').read_text()); ck(s['source']=='20987919f41efe0ad2ce9ad28b3ee4a140141dfb' and s['passed']==18 and s['postflight'],'TB237 boundary')
 s=json.loads((base/'execution-boundary.json').read_text()); ck(s['source']=='ec0a453d4d223e4d0aaee49515ecf604ded43325' and s['state']['passed']==1134 and s['state']['postflight'],'TB221 boundary')
 pins={r:(t,h) for r,t,h in re.findall(r'(?m)^\| (\d+) \| `([^`]+)` \| [^|]+ \| `([a-f0-9]{64})` \|',exact.read_text())}; ck(set(pins)==set(map(str,range(19,29))),'pins')
 for r in ('15','18'): ck(hsh(tpl(rawq,q['test'],old[r]['test']))==old[r]['normalized_sha256'],'template control')
 pd={}; ck(len({r['test'] for r in cs+gs})==53,'duplicate')
 for c in cs+gs:
  row=c['row']; t=c['test']; guard=c in gs; key='TB221-'+row if guard else row; c['key']=key
  ck(c['kind']=='GUARD' and c['expect']=='PASS' and c['binary'] in bins,'case '+key)
  if guard or row in ('27','28'):
   r=of[row if guard else {'27':'280','28':'169'}[row]]; ck(all(r[k]==c[k] for k in ('test','binary')),'TB221 '+key); p=rp(base,r)
  elif int(row)<=18:
   r=old[row]; ck(all(r[k]==c[k] for k in ('identity','test','binary')),'TB237 '+row); p=rp(p237,r); ck(hsh(p)==r['normalized_sha256'],'TB237 hash')
  else: p=tpl(rawq,q['test'],t)
  if not guard and int(row)>=19: ck(pins[row]==(t,hsh(p)),'prediction '+row)
  pd[key]=p; (o/'predictions'/(key+'.log')).write_bytes(p)
 cs+=gs; st['preflight']=True
 for c in cs:
  key=c['key']; t=c['test']; raw=o/'raw'/(key+'.log'); tm=o/'resources'/(key+'.time.txt'); work=rt/'run'/key; work.mkdir(parents=True)
  cmd=['/usr/bin/time','-v','-o',str(tm),'env','GTEST_FAIL_IF_NO_TEST_SELECTED=1','GTEST_COLOR=no',str(view/'bin'/c['binary']),'--gtest_filter='+t]
  with raw.open('wb') as f:
   proc=sp.Popen(cmd,cwd=work,stdout=f,stderr=sp.STDOUT,start_new_session=True)
   try: code=proc.wait(timeout=600)
   except sp.TimeoutExpired: os.killpg(proc.pid,signal.SIGKILL); proc.wait(); code=124
  dt=raw.read_bytes(); run=re.findall(rb'(?m)^\[ RUN      \] ([^\r\n]+)',dt); ok=re.findall(rb'(?m)^\[       OK \] ([^\r\n]+) \([0-9]+ ms\)\r?$',dt)
  okpass=code==0 and run==ok==[t.encode()] and dt.count(b'[  PASSED  ] 1 test.')==1 and b'[  SKIPPED ]' not in dt and b'[  FAILED  ]' not in dt; eq=norm(dt)==pd[key]
  w=rss=None
  if tm.exists():
   for l in tm.read_text().splitlines():
    if 'Elapsed (wall clock) time' in l:
     w=0
     for x in l.rsplit(': ',1)[1].split(':'): w=w*60+float(x)
    if 'Maximum resident set size' in l: rss=int(l.rsplit(': ',1)[1])
  st['executed']+=1; st['passed']+=int(okpass); st['normalized_equal']+=int(eq)
  r=dict(row=key,identity=c['identity'],test=t,binary=c['binary'],exit=code,verdict='PASS' if okpass else 'RED' if run and code==1 else 'ABNORMAL',normalized_sha256=hsh(norm(dt)),log_sha256=sha(raw),predicted_log_equal=eq,wall_seconds=w,peak_rss_kib=rss); rows.append(r); print(json.dumps(r),flush=True)
  ck(okpass and w is not None and w<=600,'STOP row '+key)
  if not eq: ck(not key.startswith('TB221-') and int(key)>=24,'log '+key); r['classification']='premise-miss'
 rc=0
except Exception as e: st['error']=str(e); print('STOP',e,flush=True)
finally:
 st['postflight']=bool(bf) and all(inv(p)==v for p,v in bf.items()) and all(sha(p)==h for p,h in fr.items()); st['unexecuted']=[c.get('key',c['row']) for c in cs if c.get('key',c['row']) not in {r['row'] for r in rows}]; (o/'ledger.json').write_text(json.dumps(rows,indent=2)+'\n'); (o/'execution-boundary.json').write_text(json.dumps(st,indent=2)+'\n'); (o/'SHA256SUMS').write_text(''.join(v[0]+'  '+k+'\n' for k,v in sorted(inv(o).items())))
raise SystemExit(rc if st['postflight'] else 1)
PY
