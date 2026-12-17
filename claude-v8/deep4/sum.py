#!/usr/bin/env python3
# sum.py EVFILE BASETAG [TAGS...] : paired-seed % gain vs base per instance and family, with standard errors
import sys,collections,math
f=sys.argv[1];base=sys.argv[2]
d={}
for l in open(f):
    x=l.split()
    if len(x)<4 or not x[3]: continue
    d[(x[0],x[1],x[2])]=float(x[3])
tags=sys.argv[3:] or sorted({k[0] for k in d if k[0]!=base})
insts=[];[insts.append(k[1]) for k in d if k[1] not in insts]
H=('f02','f05','f12','f18','f25','mt03','mt15')
def fam(i):
    if i in H: return 'H'
    if i in ('mt02','mt05','mt12','mt17','mt18','mt25'): return 'X'
    if i.startswith('af'): return 'D'
    if i in('n_t10_e1','n_t23_e1','n_s10a','n_s23a','gs10a','gs23a','e10','e23') or i.startswith('sp'): return 'S'
    if i in('n_c06a','n_c06b','n_t06','n_t19') or i.startswith('cl'): return 'C'
    return 'O'
print(f'{"inst":9s}', ' '.join(f'{t:>16s}' for t in tags))
agg={}
for i in insts:
    row=[]
    for t in tags:
        ds=[100*(d[(t,i,s)]/d[(base,i,s)]-1) for (tt,ii,s) in d if tt==t and ii==i and (base,i,s) in d]
        if not ds: row.append(' '*16); continue
        m=sum(ds)/len(ds); v=sum((x-m)**2 for x in ds)/(len(ds)-1) if len(ds)>1 else 0
        row.append(f'{m:+7.3f}({math.sqrt(v/len(ds)):.3f})n{len(ds)}'[:16].rjust(16))
        for F in (fam(i),'all'): agg.setdefault((t,F),[]).append((m,v/len(ds)))
    print(f'{i:9s}',' '.join(row))
for F in ('H','X','D','S','C','O','all'):
    out=[]
    for t in tags:
        a=agg.get((t,F))
        if not a: out.append(' '*16); continue
        m=sum(x for x,_ in a)/len(a); se=math.sqrt(sum(v for _,v in a))/len(a)
        out.append(f'{m:+7.3f}({se:.3f})'.rjust(16))
    print(f'{F:9s}',' '.join(out))
