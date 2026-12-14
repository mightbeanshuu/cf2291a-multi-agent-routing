"""Exhaustive oracle for the window/DAG-forced inversion lower bound."""
import itertools,random,json
from pathlib import Path
rng=random.Random(9122026);rows=[]
for trial in range(32):
 n=7;o=[rng.randrange(0,20) for _ in range(n)];pin=[rng.randrange(1,15) for _ in range(n)];witness=list(range(n));rng.shuffle(witness);ps={a:k for k,a in enumerate(witness)}
 edges=[(witness[i],witness[j]) for i in range(n) for j in range(i+1,n) if rng.random()<.13]
 windows=[(rng.randrange(ps[a]+1),rng.randrange(ps[a],n)) for a in range(n)]
 sm=sorted(range(n),key=lambda a:o[a]/pin[a]);rank={a:i for i,a in enumerate(sm)}
 reach=[[False]*n for _ in range(n)]
 for a,b in edges:reach[a][b]=True
 for a in range(n):
  for b in range(n):reach[a][b]|=windows[a][1]<windows[b][0]
 for z in range(n):
  for a in range(n):
   for b in range(n):reach[a][b]|=reach[a][z] and reach[z][b]
 forced=[sum(o[a]*pin[b]-o[b]*pin[a] for b in range(n) if rank[a]>rank[b] and reach[a][b]) for a in range(n)]
 def cost(p):return sum(o[p[i]]*pin[p[j]] for i in range(n) for j in range(i+1,n))
 smith=cost(sm);count=0;prefixes=0
 for p in itertools.permutations(range(n)):
  pos={a:k for k,a in enumerate(p)}
  if any(not lo<=pos[a]<=hi for a,(lo,hi) in enumerate(windows)) or any(pos[a]>=pos[b] for a,b in edges):continue
  count+=1;actual=cost(p);charged=0;remaining=set(p)
  for k,a in enumerate(p):
   assert smith+charged+sum(forced[b] for b in remaining)<=actual
   remaining.remove(a);charged+=sum(o[a]*pin[b]-o[b]*pin[a] for b in remaining if rank[a]>rank[b]);prefixes+=1
  assert charged==actual-smith
  for a,b in zip(p,p[1:]):
   assert not reach[b][a] and not any(reach[a][z] and reach[z][b] for z in range(n))
 assert count
 rows.append(dict(trial=trial,feasible_orders=count,prefix_bounds=prefixes))
dest=Path(__file__).resolve().parents[2]/'results/c912-forced-cost-oracle.json';dest.write_text(json.dumps(rows,indent=2));print(dict(instances=len(rows),orders=sum(r['feasible_orders'] for r in rows),prefix_bounds=sum(r['prefix_bounds'] for r in rows),passed=True))
