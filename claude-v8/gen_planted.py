#!/usr/bin/env python3
"""Mirror of official #10/#23: q≈0, sparse S (planted path ~U[80,100], else ~U[0,1]), R~U[0,1],
18% windows around the planted order, B = slack*C_smith (and >= cost(planted) if FEAS)."""
import random, sys, math
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
def cost(L, ag, a):
    t = L; c = 0
    for u in a: c += ag[u][2]*t + ag[u][3]*ag[u][1]; t += ag[u][1]
    return c
def make(n, slack, seed, feas, rpath):
    rng = random.Random(seed)
    ag = [(rng.randrange(1001)/1000, rng.randrange(50001), rng.randrange(1, 10001), rng.randrange(1, 10001)) for _ in range(n)]
    L = rng.randrange(1, 200001)
    a = list(range(n)); rng.shuffle(a); pos = {u: k for k, u in enumerate(a)}
    S = [[0 if i == j else rng.randrange(1001)/1000 for j in range(n)] for i in range(n)]
    R = [[0 if i == j else rng.randrange(1001)/1000 for j in range(n)] for i in range(n)]
    for u, v in zip(a, a[1:]):
        S[u][v] = rng.randrange(80000, 100001)/1000
        if rpath == 'zero': R[u][v] = 0
    smith = sorted(range(n), key=lambda u: ag[u][1]/ag[u][2]); cs = cost(L, ag, smith)
    B = int(cs*slack); cp = cost(L, ag, a)
    if feas: B = max(B, int(cp*1.0001)+1)
    win = [(0, n-1)]*n
    for u in rng.sample(range(n), int(round(.18*n))):
        k = pos[u]; win[u] = (max(0, k-rng.randrange(1, max(2, n//5))), min(n-1, k+rng.randrange(1, max(2, n//5))))
    lines = [f"{n} {L} {B}"] + [' '.join(map(str, x)) for x in ag]
    lines += [' '.join(f'{x:.3f}' for x in row) for mat in (S, R) for row in mat]
    lines += ['0'] + [f'{l+1} {r+1}' for l, r in win]
    return '\n'.join(lines)+'\n', a, B/cs, cp/B
for name, n, slack, seed, feas, rpath in [('p10', 450, 1.6, 9010, False, 'unif'), ('p23', 435, 1.55, 9023, False, 'unif'),
                                          ('p10f', 450, 1.6, 9110, True, 'unif'), ('p10z', 450, 1.6, 9210, False, 'zero')]:
    txt, a, s, cpb = make(n, slack, seed, feas, rpath)
    (ROOT/f'benchmarks/mirror/{name}.in').write_text(txt)
    (ROOT/f'benchmarks/mirror/{name}.witness').write_text(' '.join(str(u+1) for u in a)+'\n')
    print(name, 'slack', round(s, 3), 'cost(planted)/B', round(cpb, 3))
