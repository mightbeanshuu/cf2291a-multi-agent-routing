import sys,statistics as st
P=[list(map(int,open(f).read().split())) for f in sys.argv[2:]];n=len(P[0])
res=[]
for a in range(len(P)):
  for b in range(a+1,len(P)):
    sa=set();sb=set();d=[]
    for k in range(n):
      x,y=P[a][k],P[b][k]
      # maintain symmetric difference size incrementally
      sa.add(x);sb.add(y)
      if k%1==0: pass
    # recompute properly with counters
    inA=[0]*(n+1);inB=[0]*(n+1);diff=0;d=[]
    for k in range(n):
      x,y=P[a][k],P[b][k]
      inA[x]=1; diff+= 1 if not inB[x] else -1
      inB[y]=1; diff+= 1 if not inA[y] else -1
      d.append(diff//2)
    res.append(d)
qs=[0,0.1,0.25,0.5,0.75,0.9]
import itertools
allv=[v for d in res for v in d[20:n-20]]
print(sys.argv[1],"n",n,"displaced agents across a depth (median/90%/max):",st.median(allv),sorted(allv)[int(.9*len(allv))],max(allv),
 " share of depths with diff<=2:",round(sum(v<=2 for v in allv)/len(allv),3))
