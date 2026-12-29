import sys,math,collections
import numpy as np
def load(p):
    V=[];F=[]
    for l in open(p):
        t=l.split()
        if not t: continue
        if t[0]=='v': V.append([float(x) for x in t[1:4]])
        elif t[0]=='f': F.append([int(x.split('/')[0])-1 for x in t[1:]])
    return np.array(V),F
SV,SF=load('benchmarks/fixtures/milestone-g/genus_two.obj')
def nrm(P): 
    n=np.zeros(3)
    for i in range(len(P)): n+=np.cross(P[i],P[(i+1)%len(P)])
    return n
def creases(V,F,deg=30):
    e=collections.defaultdict(list)
    for i,f in enumerate(F):
        for k in range(len(f)): e[tuple(sorted((f[k],f[(k+1)%len(f)])))].append(i)
    N=[nrm(V[f]) for f in F]; N=[n/np.linalg.norm(n) for n in N]
    return {k for k,v in e.items() if len(v)==2 and np.dot(N[v[0]],N[v[1]])<math.cos(math.radians(deg))},e
sc,_=creases(SV,SF)
slen=sum(np.linalg.norm(SV[a]-SV[b]) for a,b in sc)
adj=collections.defaultdict(set)
for a,b in sc: adj[a].add(b); adj[b].add(a)
real=[v for v in adj if not (len(adj[v])==2 and np.linalg.norm(np.cross(*[SV[w]-SV[v] for w in adj[v]]))<1e-12)]
for p in sys.argv[1:]:
    V,F=load(p); print('==',p.split('/')[-1])
    d=collections.Counter()
    for f in F:
        for k in range(len(f)): d[(f[k],f[(k+1)%len(f)])]+=1
    und={tuple(sorted(k)) for k in d}
    closed=all(c==1 and d[(b,a)]==1 for (a,b),c in d.items())
    par=list(range(len(V)))
    def r(x):
        while par[x]!=x: par[x]=par[par[x]]; x=par[x]
        return x
    for a,b in und: par[r(a)]=r(b)
    comp=len({r(i) for i in range(len(V))})
    print('quads',len(F),'all4',all(len(set(f))==4 for f in F),'V',len(V),'E',len(und),'chi',len(V)-len(und)+len(F),'closed&oriented',closed,'components',comp)
    val=collections.Counter(collections.Counter(i for f in F for i in f).values()); print('valence',dict(val))
    vol=sum(np.dot(V[f[0]],np.cross(V[f[1]],V[f[2]]))+np.dot(V[f[0]],np.cross(V[f[2]],V[f[3]])) for f in F)/6
    area=sum(np.linalg.norm(nrm(V[f]))/2 for f in F)
    print('volume',vol,'expected',(5*3-2)*2,'area',area,'expected',2*(5*3-2)+2*(5+3)*2+2*4*2)
    ang=[];asp=[];bad=0;plan=0
    for f in F:
        P=V[f]; n=nrm(P); n/=np.linalg.norm(n); L=[np.linalg.norm(P[(i+1)%4]-P[i]) for i in range(4)]; asp.append(max(L)/min(L))
        for i in range(4):
            a=P[(i+1)%4]-P[i]; b=P[i-1]-P[i]
            if np.dot(np.cross(a,b),n)<=0: bad+=1
            ang.append(math.degrees(math.acos(np.clip(np.dot(a,b)/np.linalg.norm(a)/np.linalg.norm(b),-1,1))))
        plan=max(plan,max(abs(np.dot(P[i]-P[0],n)) for i in range(4)))
    print('angles %.1f..%.1f edge ratio max %.3f median %.3f folded corners %d max planarity %.2e'%(min(ang),max(ang),max(asp),float(np.median(asp)),bad,plan))
    oc,_=creases(V,F); olen=sum(np.linalg.norm(V[a]-V[b]) for a,b in oc)
    # every output crease must lie on a source crease line, total length equal, real corners hit exactly
    def dist(P):
        m=9
        for a,b in sc:
            A,D=SV[a],SV[b]-SV[a]; t=np.clip(np.dot(P-A,D)/np.dot(D,D),0,1); m=min(m,np.linalg.norm(P-A-t*D))
        return m
    off=max(dist(V[i]) for e in oc for i in e)
    mids=max(dist((V[a]+V[b])/2) for a,b in oc)
    cor=max(np.linalg.norm(V-SV[v],axis=1).min() for v in real)
    allv=[(v,np.linalg.norm(V-SV[v],axis=1).min()) for v in adj]
    print('sharp length out %.12f source %.12f; off-line %.1e / mid %.1e; real corners %d worst distance %.1e'%(olen,slen,off,mids,len(real),cor))
    print('straight sharp vertices without an output point:',[(v,tuple(SV[v]),float('%.2g'%x)) for v,x in allv if x>1e-9 and v not in real][:8], 'count',sum(x>1e-9 for v,x in allv))
    lo=V.min(0);hi=V.max(0); print('bbox',lo,hi)
