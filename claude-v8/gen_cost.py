#!/usr/bin/env python3
"""gen_cost.py SRC.in DST.in MODE A [seed]  -- replace o and pin of an instance (same S, R, q, pout, windows, precedence, numbering),
keep each agent's Smith RANK (so windows/precedence stay consistent with the planted order) and keep slack = B/C_smith.
MODE narrow: pin ~ U[A*10000,10000], o ~ U[A*50000,50000] (independent).   MODE keep: only report statistics."""
import sys,random
src,dst,mode=sys.argv[1],sys.argv[2],sys.argv[3]
try:A=float(sys.argv[4])
except ValueError:A=0.
seed=int(sys.argv[5]) if len(sys.argv)>5 else 1
rng=random.Random(seed)
T=open(src).read().split();n=int(T[0]);L=int(T[1]);B=int(T[2])
q=[T[3+4*i] for i in range(n)];o=[int(T[4+4*i]) for i in range(n)];pin=[int(T[5+4*i]) for i in range(n)];pout=[int(T[6+4*i]) for i in range(n)]
def cost(order,o,pin):
    ctx=L;C=0
    for a in order:C+=pin[a]*ctx+pout[a]*o[a];ctx+=o[a]
    return C
def smith(o,pin):return sorted(range(n),key=lambda a:(o[a]/pin[a],a))
sm=smith(o,pin);cs=cost(sm,o,pin);slack=B/cs
def stats(o,pin,B):
    sm=smith(o,pin);cs=cost(sm,o,pin);cr=cost(sm[::-1],o,pin);inv=lambda a,b:abs(o[a]*pin[b]-o[b]*pin[a])
    mob=[sum(inv(sm[i],sm[j]) for j in range(max(0,i-16),min(n,i+17)) if j!=i) for i in range(n)];mean=sum(mob)/n
    light=sum(1 for x in mob if x<.2*mean)/n;top=sum(sorted(mob)[n-max(1,n//10):])/sum(mob)
    tot=sum(inv(sm[i],sm[j]) for i in range(n) for j in range(i+1,n))/(n*(n-1)/2);x8=sum(inv(sm[i],sm[i+8]) for i in range(n-8))/(n-8)/tot*n/24
    import statistics as st
    return 'spread/B %.3f slack %.3f light %.3f top10 %.3f X8 %.2f cv pin %.2f o %.2f'%((cr-cs)/B,B/cs,light,top,x8,st.pstdev(pin)/st.mean(pin),st.pstdev(o)/st.mean(o))
if mode=='keep':print(src,stats(o,pin,B));sys.exit()
if mode=='narrow':
    no=[max(0,int(rng.uniform(A*50000,50000))) for _ in range(n)];npn=[max(1,int(rng.uniform(A*10000,10000))) for _ in range(n)]
elif mode=='normal':   # A = "cvo,cvp[,mo,mp]": normal o and pin with these coefficients of variation around mo / mp (defaults 30000 / 6000), clipped to the legal range
    f=[float(x) for x in sys.argv[4].split(',')];mo=f[2] if len(f)>2 else 30000;mp=f[3] if len(f)>3 else 6000
    no=[min(50000,max(0,int(rng.gauss(mo,f[0]*mo)))) for _ in range(n)];npn=[min(10000,max(1,int(rng.gauss(mp,f[1]*mp)))) for _ in range(n)]
elif mode=='skew':     # o = 50000*u^A (A=1.5 -> CV .75), pin uniform
    no=[int(50000*rng.random()**A) for _ in range(n)];npn=[max(1,int(rng.uniform(1,10000))) for _ in range(n)]
elif mode=='lognormal':  # A = "so,sp[,mo,mp]": lognormal sigma of o and pin
    f=[float(x) for x in sys.argv[4].split(',')];mo=f[2] if len(f)>2 else 30000;mp=f[3] if len(f)>3 else 6000
    import math
    no=[min(50000,max(0,int(mo*math.exp(rng.gauss(0,f[0]))))) for _ in range(n)];npn=[min(10000,max(1,int(mp*math.exp(rng.gauss(0,f[1]))))) for _ in range(n)]
elif mode=='mix':   # A = p: o ~ U[0,2500] w.p. p else U[0,50000]; pin uniform
    no=[int(rng.uniform(0,2500)) if rng.random()<A else int(rng.uniform(0,50000)) for _ in range(n)];npn=[max(1,int(rng.uniform(1,10000))) for _ in range(n)]
# give the i-th smallest new ratio to the agent of Smith rank i
pairs=sorted(zip(no,npn),key=lambda t:t[0]/t[1]);o2=[0]*n;p2=[0]*n
for k,a in enumerate(sm):o2[a],p2[a]=pairs[k]
sm2=smith(o2,p2);B2=int(slack*cost(sm2,o2,p2))
rest=T[3+4*n:];L1=['%d %d %d'%(n,L,B2)]+['%s %d %d %d'%(q[i],o2[i],p2[i],pout[i]) for i in range(n)]
p=0;L1+=[' '.join(rest[i*n:(i+1)*n]) for i in range(2*n)];p=2*n*n;m=int(rest[p]);L1+=[rest[p]]+[rest[p+1+2*i]+' '+rest[p+2+2*i] for i in range(m)]
w=rest[p+1+2*m:];L1+=[w[2*i]+' '+w[2*i+1] for i in range(n)]
open(dst,'w').write('\n'.join(L1)+'\n');print(dst,stats(o2,p2,B2))
