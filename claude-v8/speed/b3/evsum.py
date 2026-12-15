import sys,collections,math
f=sys.argv[1]; base=sys.argv[2] if len(sys.argv)>2 else 'base'
d=collections.defaultdict(list)
for l in open(f):
    t,i,s,p=l.split(); 
    if p: d[(t,i)].append(float(p))
tags=sorted({k[0] for k in d}); insts=[]
for k in d:
    if k[1] not in insts: insts.append(k[1])
fam=lambda i:'H' if i in('f02','f05','f12','f18','f25','mt03','mt15') else ('D' if i.startswith('af') else 'N')
print('inst', ' '.join(f'{t:>8}' for t in tags))
agg=collections.defaultdict(list)
for i in insts:
    if (base,i) not in d: continue
    b=sum(d[(base,i)])/len(d[(base,i)]); row=[]
    for t in tags:
        if (t,i) in d:
            g=100*(sum(d[(t,i)])/len(d[(t,i)])/b-1); row.append(f'{g:+8.3f}'); agg[(t,fam(i))].append(g); agg[(t,'all')].append(g)
        else: row.append(' '*8)
    print(f'{i:9s} {b:9.4f}',' '.join(row), f'n={len(d[(base,i)])}')
for F in ('H','D','N','all'):
    print(F, ' '.join(f'{t}:{sum(agg[(t,F)])/len(agg[(t,F)]):+.3f}%' for t in tags if agg[(t,F)]))
