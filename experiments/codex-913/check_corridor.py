import itertools
import json
import math
from pathlib import Path
import random
import subprocess
import sys

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
sys.path.insert(0,str(ROOT))
from local_judge import read_instance, judge
from official_check import compare

D=HERE/'corridor-check'
D.mkdir(exist_ok=True)
rows=[]
for seed in range(12):
    rng=random.Random(913000+seed)
    n=7;L=5;B=10000000
    agents=[(rng.randrange(1,101),rng.randrange(1,70),rng.randrange(1,40),rng.randrange(1,20)) for _ in range(n)]
    S=[[0 if i==j else rng.randrange(100001)/1000 for j in range(n)] for i in range(n)]
    R=[[0 if i==j else rng.randrange(1001)/1000 for j in range(n)] for i in range(n)]
    edges=[(i,j) for i in range(n) for j in range(i+1,n) if rng.random()<.12]
    windows=[(rng.randrange(i+1)+1,rng.randrange(i,n)+1) for i in range(n)]
    inp=D/f'{seed}.in';ref=D/f'{seed}.ref'
    text=[f'{n} {L} {B}']+[' '.join(map(str,a)) for a in agents]
    text+=[' '.join(map(str,a)) for a in S+R]+[str(len(edges))]
    text += [f'{i+1} {j+1}' for i,j in edges]+[f'{a} {b}' for a,b in windows]
    inp.write_text('\n'.join(text)+'\n');ref.write_text(' '.join(str(i+1) for i in range(n))+'\n')
    data=read_instance(inp);initial=judge(data,ref.read_text());assert initial['valid']
    alpha=1/(initial['Q']+initial['G'])
    feasible=[]
    for order in itertools.permutations(range(1,n+1)):
        result=judge(data,' '.join(map(str,order)))
        if result['valid']:
            linear=alpha*result['G']-.002*result['E']-result['cost']/B
            feasible.append((linear,result['score']))
    linear_best=max(feasible)[0]
    tangent_score=max(s for v,s in feasible if abs(v-linear_best)<1e-12)
    for mode,noise in [(0,0),(1,0),(0,2),(0,8)]:
        out=D/f'{seed}-{mode}-n{noise}.out'
        p=subprocess.run([str(HERE/'corridor_audit'),str(inp),str(ref),'10000','7',str(mode),'2' if noise else '1',str(noise)],capture_output=True,timeout=30)
        assert p.returncode==0,p.stderr
        out.write_bytes(p.stdout);check=compare(inp,out);assert check['valid']
        # Full-width search must retain the best tangent solution (or a better true-score final state).
        assert check['official_score']+1e-8>=max(initial['score'],tangent_score if not noise else 0),(seed,mode,check,tangent_score)
        rows.append(dict(seed=seed,mode=mode,noise=noise,feasible=len(feasible),**check))
(D/'report.json').write_text(json.dumps(rows,indent=2))
print(json.dumps(dict(runs=len(rows),feasible_orders=sum(r['feasible'] for r in rows[::4]),all_valid=True,incremental_audit=True)))
