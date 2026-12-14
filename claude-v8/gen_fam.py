#!/usr/bin/env python3
"""Family mirrors for official #13 (risk-conflict), #6 (planted path + low background), #9 (narrow S)."""
import random, math
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
def cost(L, ag, a):
    t=L;c=0
    for u in a: c+=ag[u][2]*t+ag[u][3]*ag[u][1]; t+=ag[u][1]
    return c
def emit(name, n, wf, slack, seed, Sfun, Rfun, planted_noise=None, qscale=1.0):
    rng=random.Random(seed)
    ag=[(round(rng.random()*100*qscale,3), rng.randrange(50001), rng.randrange(1,10001), rng.randrange(1,10001)) for _ in range(n)]
    L=rng.randrange(1,200001)
    smith=sorted(range(n), key=lambda u: ag[u][1]/ag[u][2]); cs=cost(L,ag,smith)
    if planted_noise is None: a=list(range(n)); rng.shuffle(a)
    else: a=sorted(range(n), key=lambda u: math.log((ag[u][1]+1)/ag[u][2])+rng.gauss(0,planted_noise))
    pos={u:k for k,u in enumerate(a)}
    S=[[0.0]*n for _ in range(n)]; R=[[0.0]*n for _ in range(n)]
    for i in range(n):
        for j in range(n):
            if i!=j: S[i][j]=Sfun(rng); R[i][j]=Rfun(rng,S[i][j])
    if planted_noise is not None:
        for u,v in zip(a,a[1:]): S[u][v]=rng.uniform(80,100); R[u][v]=Rfun(rng,S[u][v])
    B=int(cs*slack)
    if planted_noise is not None: B=max(B,int(cost(L,ag,a)*1.0001)+1)
    win=[(0,n-1)]*n
    # windows centred on a cost-reasonable order (Smith with noise) so tight budgets stay feasible
    ref=sorted(range(n), key=lambda u: math.log((ag[u][1]+1)/ag[u][2])+rng.gauss(0,0.7)) if planted_noise is None else a
    rp={u:k for k,u in enumerate(ref)}
    if planted_noise is None and cost(L,ag,ref)>B: ref=smith; rp={u:k for k,u in enumerate(ref)}
    for u in rng.sample(range(n), int(round(wf*n))):
        k=rp[u]; win[u]=(max(0,k-rng.randrange(1,max(2,n//5))), min(n-1,k+rng.randrange(1,max(2,n//5))))
    lines=[f"{n} {L} {B}"]+[' '.join(map(str,x)) for x in ag]
    lines+=[' '.join(f'{x:.3f}' for x in row) for mat in (S,R) for row in mat]
    lines+=['0']+[f'{l+1} {r+1}' for l,r in win]
    (ROOT/f'benchmarks/mirror/{name}.in').write_text('\n'.join(lines)+'\n')
    if planted_noise is not None: (ROOT/f'benchmarks/mirror/{name}.witness').write_text(' '.join(str(u+1) for u in a)+'\n')
    print(name, 'B/cs', round(B/cs,3))
emit('m13',450,.18,1.55,1313, lambda r: r.uniform(0,88), lambda r,s: min(1,max(0,.75*(s/88)**1.3+r.uniform(-.1,.1))), qscale=.86)
emit('m06',450,.18,1.40,1306, lambda r: r.uniform(0,45), lambda r,s: r.uniform(0,.9), planted_noise=1.0, qscale=.86)
emit('m19',270,.18,1.50,1319, lambda r: r.uniform(0,45), lambda r,s: r.uniform(0,.9), planted_noise=1.0, qscale=.92)
emit('m09',345,.71,1.05,1309, lambda r: r.uniform(25,60), lambda r,s: r.uniform(0,.9), qscale=.92)
emit('m22',390,.71,1.05,1322, lambda r: r.uniform(25,60), lambda r,s: r.uniform(0,.9), qscale=.92)
