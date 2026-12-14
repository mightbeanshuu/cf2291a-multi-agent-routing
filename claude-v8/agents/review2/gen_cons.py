#!/usr/bin/env python3
"""Instance that starves fastBeam's candidate scan: the first positions can only be taken by agents late in Smith order,
with a few positions of slack so the Hall test is NOT tight (dcrit == n-1, 'restricted' false).
usage: gen_cons.py seed n nlate slack > file"""
import sys,random
seed=int(sys.argv[1]); n=int(sys.argv[2]); nlate=int(sys.argv[3]); slack=int(sys.argv[4])
rnd=random.Random(seed)
q=[rnd.uniform(0,100) for _ in range(n)]; o=[rnd.randint(1000,50000) for _ in range(n)]
pin=[rnd.randint(1,10000) for _ in range(n)]; pout=[rnd.randint(1,10000) for _ in range(n)]
order=sorted(range(n),key=lambda a:(o[a]/pin[a],a)); rk=[0]*n
for t,a in enumerate(order): rk[a]=t
L=30000
l=[1]*n; r=[n]*n
free=slack                      # agents that may go anywhere (they sit just below the late block in Smith order)
for a in range(n):
    if rk[a]>=n-nlate: l[a]=1; r[a]=nlate+slack          # late-in-Smith agents must come first
    elif rk[a]>=n-nlate-free: l[a]=1; r[a]=n              # the slack agents
    else: l[a]=nlate+slack+1; r[a]=n                      # everything early-in-Smith is locked out of the prefix
feas=[a for a in order if rk[a]>=n-nlate]+[a for a in order if n-nlate-free<=rk[a]<n-nlate]+[a for a in order if rk[a]<n-nlate-free]
c=0;t=L
for a in feas: c+=pin[a]*t+pout[a]*o[a]; t+=o[a]
B=int(c*1.25)
out=['%d %d %d'%(n,L,B)]
for a in range(n): out.append('%.3f %d %d %d'%(q[a],o[a],pin[a],pout[a]))
for a in range(n): out.append(' '.join('0.000' if a==b else '%.3f'%rnd.uniform(0,100) for b in range(n)))
for a in range(n): out.append(' '.join('0.000' if a==b else '%.3f'%rnd.uniform(0,1) for b in range(n)))
out.append('0')
for a in range(n): out.append('%d %d'%(l[a],r[a]))
print('\n'.join(out))
