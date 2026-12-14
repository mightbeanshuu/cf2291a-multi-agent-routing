#!/usr/bin/env python3
"""mirror10: S = 100*Phi(sqrt(cs)*z_col + sqrt(rs)*z_row + sqrt(1-cs-rs)*e) (uniform marginals + column/row effects). args: src dst cs rs [tests]"""
import random,sys,math
src,dst,cs,rs=sys.argv[1],sys.argv[2],float(sys.argv[3]),float(sys.argv[4])
tests=sys.argv[5].split(',') if len(sys.argv)>5 else [f't{t:02d}' for t in range(1,26) if t not in (6,10,13,19,23)]
Phi=lambda x:0.5*(1+math.erf(x/math.sqrt(2)))
for name in tests:
    lines=open(f'{src}/{name}.in').read().split('\n')
    n=int(lines[0].split()[0])
    rng=random.Random(10000+int(name[1:]))
    zc=[rng.gauss(0,1) for _ in range(n)];zr=[rng.gauss(0,1) for _ in range(n)]
    a,b,c=math.sqrt(cs),math.sqrt(rs),math.sqrt(max(0,1-cs-rs))
    for i in range(n):
        lines[1+n+i]=' '.join('0.000' if i==j else f'{round(100000*Phi(a*zc[j]+b*zr[i]+c*rng.gauss(0,1)))/1000:.3f}' for j in range(n))
    open(f'{dst}/{name}.in','w').write('\n'.join(lines))
