# ana.py LOG [round] : summarise TR lines of one instrumented run
import sys,re
L=[l for l in open(sys.argv[1]) if l.startswith('TR ')]
rd=int(sys.argv[2]) if len(sys.argv)>2 else None
rows=[]
for l in L:
    a,b,c,d=l.split('|');f=a.split()
    r=dict(rd=int(f[1]),W=int(f[2]),k=int(f[3]))
    for x in f[4:]:
        kk,v=x.split('=');r[kk]=float(v)
    r['T']=list(map(float,b.split()[1:]));r['C']=list(map(float,c.split()[1:]));r['B']=list(map(float,d.split()[1:]))
    rows.append(r)
rds=sorted(set(r['rd'] for r in rows))
fin={}
for l in open(sys.argv[1]):
    if l.startswith('TRFIN'):
        f=l.split();fin[int(f[1])]=l.strip()
for R in rds:
    if rd is not None and R!=rd: continue
    rr=[r for r in rows if r['rd']==R];n=len(rr)
    out=next((r for r in rr if r['kept']==0),None)
    chkbad=max((abs(r['key']-r['chk']) for r in rr if r['in']==1 and r['chk']!=0),default=0)
    defs=[r['cut']-r['key'] for r in rr]
    pos=sum(1 for d in defs if d>0)
    print(f"round {R} W={rr[0]['W']} n={n} keycheck maxdiff={chkbad:.2e}  depths with key<cut: {pos}/{n}")
    print("  ",fin.get(R,''))
    if out:
        k=out['k'];T,C,Bv=out['T'],out['C'],out['B']
        nm=['links','cost','hin','hout','auc']
        print(f"  first out k={k} ({k/n:.2f}n) st={int(out['st'])} cnt={int(out['cnt'])} rank={int(out['rank'])}/{int(out['P'])} We={int(out['We'])} deficit={out['cut']-out['key']:.5f} (best-key {out['best']-out['key']:.5f})")
        print("   T-C: "+"  ".join(f"{nm[i]}={T[i]-C[i]:+.5f}" for i in range(5)))
        print("   T-B: "+"  ".join(f"{nm[i]}={T[i]-Bv[i]:+.5f}" for i in range(5)))
    # deficit profile in deciles
    prof=[]
    for q in range(10):
        seg=[r for r in rr if q*n//10<=r['k']<(q+1)*n//10]
        if not seg: continue
        md=max(r['cut']-r['key'] for r in seg);sts=sorted(set(int(r['st']) for r in seg))
        prof.append(f"{md:+.4f}"+("" if sts==[0] else "s"+"".join(map(str,sts))))
    print("   max deficit per decile:"," ".join(prof))
    # component deficits averaged over depths where key<cut
    bad=[r for r in rr if r['cut']>r['key']]
    if bad:
        nm=['links','cost','hin','hout','auc']
        avg=[sum(r['T'][i]-r['C'][i] for r in bad)/len(bad) for i in range(5)]
        print("   mean T-C over pruned depths: "+"  ".join(f"{nm[i]}={avg[i]:+.5f}" for i in range(5)))
