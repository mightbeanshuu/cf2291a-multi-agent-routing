import sys,collections
d=collections.defaultdict(list)
for l in open(sys.argv[1]):
    f=l.split()
    if len(f)<4: continue
    fam=f[0].split('_')[0]; a,b=float(f[2]),float(f[3]); d[fam].append((a,b,f[0]))
tot=[0,0]
for fam,v in d.items():
    A=sum(x[0] for x in v);B=sum(x[1] for x in v);tot[0]+=A;tot[1]+=B
    print(f"{fam:8s} n={len(v):3d} A={A:9.3f} B={B:9.3f} diff={B-A:+.3f} ({100*(B-A)/A:+.3f}%)  wins {sum(x[1]>x[0]+1e-9 for x in v)}/{sum(abs(x[1]-x[0])>1e-9 for x in v)}")
print(f"TOTAL A={tot[0]:.3f} B={tot[1]:.3f} diff={tot[1]-tot[0]:+.3f}")
if len(sys.argv)>2:
    for fam,v in d.items():
        for a,b,n in v:
            if abs(b-a)>0.02: print(f"  {n:12s} {a:8.3f} {b:8.3f} {b-a:+.3f}")
