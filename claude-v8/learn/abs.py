#!/usr/bin/env python3
# abs.py RES... : per-call % deltas (new vs base), mean +- se, wins; per family
import sys,statistics as st
def fam(t):
    t=t.replace('.in','')
    if t[0]=='t':
        k=int(t[1:3]);return 'dense' if k in(1,2,11,14,15,13) else 'win' if k in(3,4,9,16,17,22) else 'prec' if k in(5,8,12,18,21,25) else 'sparse'
    return {'d':'dense','m':'prec','w':'win','s':'sparse'}.get(t[0],'other')
D={};allc=[]
for f in sys.argv[1:]:
    for ln in open(f):
        if '|' not in ln:continue
        h,b=ln.split('|');h=h.split();t=h[0];a=[float(x) for x in h[1:]];b=[float(x) for x in b.split()]
        for x,y in zip(a,b):
            if x>0 and y>0:d=100*(y-x)/x;allc.append(d);D.setdefault(fam(t),[]).append(d)
def rep(k,v):print('%-7s calls %3d mean %+.4f%% se %.4f wins %d/%d'%(k,len(v),st.mean(v),st.stdev(v)/len(v)**.5 if len(v)>1 else 0,sum(x>0 for x in v),sum(x!=0 for x in v)))
for k,v in sorted(D.items()):rep(k,v)
rep('ALL',allc)
