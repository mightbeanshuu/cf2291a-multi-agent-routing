#!/usr/bin/env python3
# st.py res/TAG.txt [...] : paired summary. Per-instance delta averaged over seeds; total % = sum(b-a)/sum(a);
# se from per-instance deltas (instances as the unit). Wins counted per (inst,seed) pair.
import sys,math,collections,os
rows=[]
for f in sys.argv[1:]:
    for ln in open(f):
        t=ln.split()
        if len(t)>=4:rows.append((t[0],t[1],float(t[2]),float(t[3])))
by=collections.defaultdict(list)
for i,s,a,b in rows:by[i].append((a,b))
A=sum(a for i,s,a,b in rows);Bv=sum(b for i,s,a,b in rows)
d=[sum(b-a for a,b in v)/len(v) for v in by.values()];ma=[sum(a for a,b in v)/len(v) for v in by.values()]
k=len(d);tot=sum(d);SA=sum(ma)
se=math.sqrt(sum((x-tot/k)**2 for x in d)/(k-1))*math.sqrt(k) if k>1 else 0
w=sum(b>a+1e-9 for i,s,a,b in rows);l=sum(b<a-1e-9 for i,s,a,b in rows)
print('%-14s n=%d inst=%d  A=%.3f B=%.3f  delta %+.3f%% (se %.3f%%)  per-25-tests %+.2f pts  wins %d/%d losses %d'%(','.join(os.path.basename(x)[:-4] for x in sys.argv[1:]),len(rows),k,A/len(rows)*k,Bv/len(rows)*k,100*tot/SA,100*se/SA,25*tot/k,w,len(rows),l))
if '-v' in sys.argv[0:1] or len(sys.argv)>1 and sys.argv[-1].endswith('.txt') and False:pass
