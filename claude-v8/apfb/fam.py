#!/usr/bin/env python3
# fam.py res/TAG.txt : per-family paired summary (dense/windowed/precedence/sparse by 2-digit test id in the instance name)
import sys,math,collections,re
FAM={'dense':[1,2,11,14,15],'windowed':[3,4,9,16,17,22],'precedence':[5,8,12,18,21,25],'sparse':[10,23]}
rows=[]
for f in sys.argv[1:]:
    for ln in open(f):
        t=ln.split()
        if len(t)>=4:rows.append((t[0],t[1],float(t[2]),float(t[3])))
def summ(name,rs):
    if not rs:return
    by=collections.defaultdict(list)
    for i,s,a,b in rs:by[i].append((a,b))
    d=[sum(b-a for a,b in v)/len(v) for v in by.values()];ma=[sum(a for a,b in v)/len(v) for v in by.values()];k=len(d);SA=sum(ma);tot=sum(d)
    se=math.sqrt(sum((x-tot/k)**2 for x in d)/(k-1))*math.sqrt(k) if k>1 else 0
    w=sum(b>a+1e-9 for i,s,a,b in rs);l=sum(b<a-1e-9 for i,s,a,b in rs)
    print('  %-11s pairs %3d inst %2d  delta %+.3f%% (se %.3f%%)  wins %d losses %d'%(name,len(rs),k,100*tot/SA,100*se/SA,w,l))
for fn,ids in FAM.items():
    summ(fn,[r for r in rows if int(re.search(r'(\d\d)',r[0]).group(1)) in ids])
summ('ALL',rows)
