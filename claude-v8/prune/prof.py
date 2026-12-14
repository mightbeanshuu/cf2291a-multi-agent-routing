import sys
for fn in sys.argv[1:]:
    rows=[]
    for l in open(fn):
        if not l.startswith('TR '):continue
        a,b,c,d=l.split('|');f=a.split();k=int(f[3]);kv=dict(x.split('=') for x in f[4:])
        rows.append((k,float(kv['key']),float(kv['cut']),list(map(float,b.split()[1:])),list(map(float,c.split()[1:]))))
    n=len(rows);print(fn,"  k  def(cut-key)  T-C: links cost hin hout auc")
    for q in [0.02,0.05,0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,0.98]:
        k,key,cut,T,C=rows[int(q*n)]
        print(f"  {k:4d} {cut-key:+.5f}  "+" ".join(f"{T[i]-C[i]:+.5f}" for i in range(5)))
