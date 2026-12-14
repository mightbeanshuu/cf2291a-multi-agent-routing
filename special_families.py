from benchmark import ROOT,generate,write
from pathlib import Path
import random
folder=ROOT/'benchmarks/special';folder.mkdir(exist_ok=True)
for name,n in [('gain-fixed-cost',200),('clustered-gain',200),('cost-only',300),('zero-outputs',200)]:
 d,w=generate(n,'windows' if name=='cost-only' else 'random',97401+n)
 if name in ('gain-fixed-cost','clustered-gain'):
  d['agents']=[(0,0,1,1)]*n;d['L']=1;d['B']=10*n;d['R']=[[0]*n for _ in range(n)]
  if name=='clustered-gain':
   rng=random.Random(992)
   d['S']=[[0 if i==j else rng.uniform(90,100) if i//8==j//8 else rng.uniform(0,10) for j in range(n)] for i in range(n)]
 if name=='cost-only':d['S']=[[0]*n for _ in range(n)];d['R']=[[0]*n for _ in range(n)]
 if name=='zero-outputs':
  d['agents']=[(q,0 if u%2 else o,pi,po) for u,(q,o,pi,po) in enumerate(d['agents'])]
 path=folder/(name+'.in');write(d,path);path.with_suffix('.witness').write_text(' '.join(str(u+1) for u in w))
