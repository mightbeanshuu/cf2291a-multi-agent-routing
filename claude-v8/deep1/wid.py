#!/usr/bin/env python3
# wid.py EVFILE BASETAG : mean achieved-width ratio (sum of round Wavg) vs base, per family
import sys,collections
d={}
for l in open(sys.argv[1]):
    x=l.split()
    if len(x)<5: continue
    w=sum(float(f.split('/')[1]) for f in x[4:] if '/' in f); d[(x[0],x[1],x[2])]=w
base=sys.argv[2]; r=collections.defaultdict(list)
H=('f02','f05','f12','f18','f25','mt03','mt15')
fam=lambda i:'H' if i in H else 'D' if i.startswith('af') else 'S' if i in('n_t10_e1','n_t23_e1','n_s10a','n_s23a') else 'C' if i in ('n_c06a','n_t06','n_t19') else 'O'
for (t,i,s),w in d.items():
    if t!=base and (base,i,s) in d and d[(base,i,s)]>0: r[(t,fam(i))].append(w/d[(base,i,s)])
for k in sorted(r): print(k, f'{sum(r[k])/len(r[k]):.3f}', len(r[k]))
