#!/usr/bin/env python3
"""Official-mirror suite: one local case per preliminary test, matching probe-decoded
n, m/n, windowed fraction and budget slack (B / unconstrained Smith min cost)."""
import random, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
# test: (n, m/n, windowed fraction, slack)   from results/official-probe1 + probe2
T = {1:(275,0,.18,1.65),2:(350,0,.18,1.45),3:(440,0,.71,1.15),4:(300,0,.46,1.02),5:(390,4,.71,1.02),
     6:(450,0,.18,1.40),7:(70,0,.71,1.10),8:(270,2,.71,1.15),9:(345,0,.71,1.05),10:(450,0,.18,1.60),
     11:(200,0,.18,1.60),12:(390,10,.46,1.02),13:(450,0,.18,1.55),14:(315,0,.18,1.60),15:(425,0,.18,1.45),
     16:(150,0,.71,1.15),17:(370,0,.46,1.02),18:(445,4,.71,1.02),19:(270,0,.18,1.50),20:(25,0,.71,1.02),
     21:(290,2,.71,1.20),22:(390,0,.71,1.05),23:(435,0,.18,1.55),24:(70,0,.14,1.70),25:(420,10,.46,1.02)}
def cost(L, ag, a):
    t = L; c = 0
    for u in a: o, pi, po = ag[u][1], ag[u][2], ag[u][3]; c += pi*t + po*o; t += o
    return c
def make(test, seed):
    n, mr, wf, slack = T[test]; rng = random.Random(seed)
    ag = [(rng.randrange(100001)/1000, rng.randrange(50001), rng.randrange(1,10001), rng.randrange(1,10001)) for _ in range(n)]
    L = rng.randrange(1, 200001)
    smith = sorted(range(n), key=lambda u: ag[u][1]/ag[u][2]); cs = cost(L, ag, smith)
    B = int(cs*slack)
    # planted order: Smith with random adjacent perturbations until cost ~ B/1.03 (or Smith itself if slack tiny)
    a = smith[:]; target = B/1.03
    if cost(L, ag, a) < target:
        lo, hi = 0.0, 50.0   # noise scale on log-ratio key
        import math
        for _ in range(30):
            mid = (lo+hi)/2; r2 = random.Random(seed+7)
            b = sorted(range(n), key=lambda u: math.log((ag[u][1]+1)/ag[u][2]) + r2.gauss(0, mid))
            if cost(L, ag, b) <= target: lo = mid; a = b
            else: hi = mid
    B = max(B, int(cost(L, ag, a)*1.0001)+1)
    pos = {u:k for k,u in enumerate(a)}
    S = [[0 if i==j else rng.randrange(100001)/1000 for j in range(n)] for i in range(n)]
    R = [[0 if i==j else rng.randrange(1001)/1000 for j in range(n)] for i in range(n)]
    m = int(mr*n); edges = set()
    while len(edges) < m:
        i, j = sorted(rng.sample(range(n), 2)); edges.add((a[i], a[j]))
    win = [(0, n-1)]*n
    for u in rng.sample(range(n), int(round(wf*n))):
        k = pos[u]; win[u] = (max(0, k-rng.randrange(1, max(2, n//5))), min(n-1, k+rng.randrange(1, max(2, n//5))))
    lines = [f"{n} {L} {B}"] + [' '.join(map(str, x)) for x in ag]
    lines += [' '.join(f'{x:.3f}' for x in row) for mat in (S, R) for row in mat]
    lines += [str(len(edges))] + [f'{u+1} {v+1}' for u, v in sorted(edges)] + [f'{l+1} {r+1}' for l, r in win]
    return '\n'.join(lines)+'\n', B/cs
for t in T:
    txt, s = make(t, 777000+t)
    (ROOT/f'benchmarks/mirror/t{t:02d}.in').write_text(txt)
    print(t, T[t], 'slack', round(s, 3))
