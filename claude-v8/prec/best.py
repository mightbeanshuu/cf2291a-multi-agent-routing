#!/usr/bin/env python3
# best.py TAGS... : per-instance best over all tags vs K1 mean (seeds 1,2)
import sys,collections
best=collections.defaultdict(float); base=collections.defaultdict(list)
for t in sys.argv[1:]:
    for l in open('res_%s.txt'%t):
        a,s,v=l.split(); best[a]=max(best[a],float(v))
for l in open('res_K1.txt'):
    a,s,v=l.split(); base[a].append(float(v))
tot=0
for a in sorted(best):
    b=sum(base[a])/len(base[a]); d=100*(best[a]-b)/b; tot+=d; print(a,'%.4f %.4f %+.3f%%'%(b,best[a],d))
print('mean best-known gain %+.3f%%'%(tot/len(best)))
