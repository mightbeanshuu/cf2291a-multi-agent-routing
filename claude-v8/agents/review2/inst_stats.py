#!/usr/bin/env python3
# per-instance structural stats: n, window tightness, precedence count, smith cost / B
import sys,glob,os
for f in sorted(sum([glob.glob(g) for g in sys.argv[1:]],[])):
    tok=open(f).read().split(); it=iter(tok)
    n=int(next(it)); L=int(next(it)); B=int(next(it))
    q=[];o=[];pi=[];po=[]
    for i in range(n):
        q.append(float(next(it)));o.append(int(next(it)));pi.append(int(next(it)));po.append(int(next(it)))
    for _ in range(2*n*n): next(it)
    m=int(next(it))
    for _ in range(2*m): next(it)
    l=[];r=[]
    for i in range(n): l.append(int(next(it)));r.append(int(next(it)))
    order=sorted(range(n),key=lambda a:o[a]/pi[a])
    c=0;t=L
    for a in order: c+=pi[a]*t+po[a]*o[a]; t+=o[a]
    w=[r[i]-l[i]+1 for i in range(n)]
    full=sum(1 for x in w if x==n)
    print('%-28s n=%3d m=%4d smith/B=%.4f Qavg=%.1f meanwin=%.1f fullwin=%d minwin=%d'%(f[-28:],n,m,c/B,sum(q)/n,sum(w)/n,full,min(w)))
