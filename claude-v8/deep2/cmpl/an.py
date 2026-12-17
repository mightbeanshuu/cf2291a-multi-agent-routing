import sys,math,numpy as np
sys.path.insert(0,'/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/basin')
from ana import load
inst,DF=sys.argv[1],sys.argv[2]; comp=sys.argv[3].split(','); aps=sys.argv[4].split(',') if len(sys.argv)>4 else []
d=load(inst); n=d['n']; O=d['O']; pin=d['pin']
sm=sorted(range(n),key=lambda a:O[a]/pin[a]); rk={a:i for i,a in enumerate(sm)}
L=open(DF).read().split('\n'); invB=float(L[0].split()[1])
info={}
for l in L[1:]:
    if '|' not in l: continue
    a,b=l.split('|'); a=a.split(); pre=[int(x) for x in b.split()]
    info[int(a[0])]=dict(val=float(a[1]),cost=float(a[2])*invB,H=float(a[3]),mr=int(a[5]),pre=pre)
allk=sorted(((v['val']-v['cost']+v['H']),i) for i,v in info.items())[::-1]; krank={i:r for r,(k,i) in enumerate(allk)}
sc={}
for fn in comp:
    for l in open(fn):
        a=l.split()
        if len(a)>=4 and a[2]=='points:': sc.setdefault(int(a[0]),[]).append(float(a[3]))
apv=[]
for fn in aps:
    m={}
    for l in open(fn):
        a=l.split(); m[int(a[0])]=float(a[1])
    apv.append(m)
rows=[]
for i,s in sc.items():
    v=info[i]; pl=set(v['pre']); mx=max(rk[a] for a in pl)
    holes=[a for a in range(n) if a not in pl and rk[a]<mx]
    lag=sum(mx-rk[a] for a in holes)
    r=[krank[i],v['val']-v['cost']+v['H'],v['val'],v['cost'],v['H'],len(holes),lag,mx-v['mr'],math.log(np.mean(s)),np.std(s)/np.mean(s)]
    r+= [m[i] for m in apv]
    rows.append(r)
x=np.array(rows); y=x[:,8]
print('states',len(x),'mean completion sd (rel) %.4f'%x[:,9].mean(),' spread of mean log %.4f'%(y.max()-y.min()))
names=['krank','key','val','cost','H','holes','holelag','frontlag']+['AP%d'%k for k in range(len(apv))]
cols=[0,1,2,3,4,5,6,7]+list(range(10,10+len(apv)))
for nm,c in zip(names,cols): print('corr(%s, log score) %+.3f'%(nm,np.corrcoef(x[:,c],y)[0,1]))
# regress y on key + one extra feature
for nm,c in zip(names[2:],cols[2:]):
    A=np.c_[x[:,1],x[:,c],np.ones(len(x))]; cf,*_=np.linalg.lstsq(A,y,rcond=None); r=np.corrcoef(A@cf,y)[0,1]
    print('key+%s r %.3f'%(nm,r))
if apv:
    for k in range(len(apv)):
        z=x[:,2]-x[:,3]+x[:,10+k]/36200
        print('val-cost+AP%d/GQ corr %+.3f'%(k,np.corrcoef(z,y)[0,1]))
b=np.argmax(y); print('best completion krank',int(x[b,0]),'score %.4f'%math.exp(y[b]))
o=np.argsort(-y)[:10]; print('top10 by completion kranks',[int(x[k,0]) for k in o])
