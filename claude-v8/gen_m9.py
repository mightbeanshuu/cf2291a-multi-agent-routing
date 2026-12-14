#!/usr/bin/env python3
"""mirror9 = mirror7 with S re-drawn iid U[0,100] (probe41/42, 13 Dec: official dense S ~ uniform) on non-sparse/non-clustered tests."""
import random,sys
src,dst=sys.argv[1],sys.argv[2]
keep={'t06','t10','t13','t19','t23'}
for t in range(1,26):
    name=f't{t:02d}'
    lines=open(f'{src}/{name}.in').read().split('\n')
    n=int(lines[0].split()[0])
    if name not in keep:
        rng=random.Random(9000+t)
        for i in range(n):
            lines[1+n+i]=' '.join('0.000' if i==j else f'{rng.randrange(100001)/1000:.3f}' for j in range(n))
    open(f'{dst}/{name}.in','w').write('\n'.join(lines))
