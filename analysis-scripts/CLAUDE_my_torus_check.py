import sys, math, collections
def load(p):
    V=[];F=[]
    for l in open(p):
        t=l.split()
        if not t: continue
        if t[0]=='v': V.append(tuple(map(float,t[1:4])))
        elif t[0]=='f': F.append([int(x.split('/')[0])-1 for x in t[1:]])
    return V,F
sub=lambda a,b:tuple(x-y for x,y in zip(a,b)); dot=lambda a,b:sum(x*y for x,y in zip(a,b))
cross=lambda a,b:(a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]); nrm=lambda a:math.sqrt(dot(a,a))
V,F=load(sys.argv[1]); IV,IF=load(sys.argv[2])
E=collections.Counter(); D=collections.Counter()
for f in F:
    for i in range(len(f)):
        a,b=f[i],f[(i+1)%len(f)]; D[(a,b)]+=1; E[frozenset((a,b))]+=1
print("V",len(V),"E",len(E),"F",len(F),"chi",len(V)-len(E)+len(F),"nonquad",sum(len(f)!=4 for f in F))
print("edges not used twice",sum(c!=2 for c in E.values()),"directed dup",sum(c!=1 for c in D.values()))
val=collections.Counter(); 
for e in E:
    for v in e: val[v]+=1
print("valence",collections.Counter(val.values()))
# connectivity
adj=collections.defaultdict(set)
for e in E:
    a,b=tuple(e); adj[a].add(b); adj[b].add(a)
seen={0};st=[0]
while st:
    for y in adj[st.pop()]:
        if y not in seen: seen.add(y); st.append(y)
print("connected",len(seen)==len(V))
angs=[];L=[];sj=[];minout=9
R,r=1.6,0.55
def outward(c):
    # torus axis = the coordinate with smallest extent
    ax=AX; q=[c[i] for i in range(3) if i!=ax]; rho=math.hypot(*q); 
    k=[0,0,0]; j=0
    for i in range(3):
        if i!=ax: k[i]=q[j]/rho*R; j+=1
    return sub(c,tuple(k))
ext=[max(v[i] for v in IV)-min(v[i] for v in IV) for i in range(3)]; AX=ext.index(min(ext))
signs=collections.Counter(); planar=0; warp=0
for f in F:
    P=[V[i] for i in f]; n=cross(sub(P[2],P[0]),sub(P[3],P[1])); c=tuple(sum(p[i] for p in P)/4 for i in range(3))
    signs[dot(n,outward(c))>0]+=1
    for i in range(4):
        a=sub(P[(i+1)%4],P[i]); b=sub(P[i-1],P[i]); angs.append(math.degrees(math.acos(max(-1,min(1,dot(a,b)/nrm(a)/nrm(b))))))
        L.append(nrm(a)); sj.append(dot(cross(a,b),n)/(nrm(n)*nrm(a)*nrm(b)))
    warp=max(warp,abs(dot(sub(P[1],P[0]),n)-dot(sub(P[2],P[0]),n)*0)/nrm(n)/max(nrm(sub(P[1],P[0])),1e-30) if 0 else abs(dot(cross(sub(P[1],P[0]),sub(P[2],P[0])),sub(P[3],P[0])))/ (nrm(sub(P[1],P[0]))**3))
print("normals outward/inward",dict(signs)); print("angles %.2f..%.2f"%(min(angs),max(angs)),"edge %.4f..%.4f"%(min(L),max(L)),"scaledJ min %.4f"%min(sj),"warp(vol/edge^3) %.4f"%warp)
AR=[max(L[4*i:4*i+4])/min(L[4*i:4*i+4]) for i in range(len(F))]; print("aspect max %.2f mean %.2f"%(max(AR),sum(AR)/len(AR)))
pos=collections.Counter(tuple(round(x,9) for x in v) for v in V); print("coincident positions",sum(c>1 for c in pos.values()))
area=sum(nrm(cross(sub(V[f[2]],V[f[0]]),sub(V[f[3]],V[f[1]])))/2 for f in F)
ia=sum(nrm(cross(sub(IV[f[1]],IV[f[0]]),sub(IV[f[2]],IV[f[0]])))/2 for f in IF); print("area quad %.4f input %.4f ratio %.4f"%(area,ia,area/ia))
