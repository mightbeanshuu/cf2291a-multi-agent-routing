#!/usr/bin/env python3
"""pred.py TAG [BASE=hr1] : predicted judge points per build = sum_t judgeBase_t * local_b_t/local_base_t (local = seed mean).
Judge base = mean of the identical hr1 runs (hr1,hr1b,hr1c). Compares with actual judge totals where known."""
import sys,collections,statistics as st
tag=sys.argv[1];base=sys.argv[2] if len(sys.argv)>2 else 'hr1'
J={l.split()[0]:list(map(float,l.split()[1:])) for l in open('judge.txt') if not l.startswith('#')}
JB=[st.mean(J[k][i] for k in ('hr1','hr1b','hr1c')) for i in range(25)]
L=collections.defaultdict(list)
for l in open('runs.csv'):
    t,b,te,r,p=l.strip().split(',')
    if t==tag:L[(b,int(te))].append(float(p))
bins=sorted({b for b,_ in L})
lb={te:st.mean(L[(base,te)]) for te in range(1,26)}
print('judge %s (3-run mean) %.3f'%(base,sum(JB)))
for b in bins:
    pr=[JB[te-1]*st.mean(L[(b,te)])/lb[te] for te in range(1,26)]
    d=sum(pr)-sum(JB)
    act={'hr1':'908.828/908.865/908.854','c0':'%.3f'%sum(J['c0']),'hr2':'%.3f'%sum(J['hr2']),'lm1':'%.3f'%sum(J['lm1'])}.get(b,'-')
    big=sorted(((pr[i]-JB[i],i+1) for i in range(25)),key=lambda x:-abs(x[0]))[:4]
    print('%-6s predicted %.3f (delta %+.3f) | judge %s | top tests %s'%(b,sum(pr),d,act,' '.join('#%d %+.3f'%(i,v) for v,i in big)))
# seed noise of local per-test for base
sd=[st.stdev(L[(base,te)]) if len(L[(base,te)])>1 else 0 for te in range(1,26)]
print('local %s seed sd per test:'%base,' '.join('#%d %.3f'%(i+1,s) for i,s in enumerate(sd)))
print('local level vs judge (hr1 local mean / judge):',' '.join('#%d %.3f'%(te,lb[te]/JB[te-1]) for te in range(1,26)))
