import sys, collections, statistics as st
def load(f):
    d=collections.defaultdict(dict); fam={}
    for l in open(f):
        a=l.split('\t')
        if len(a)<4 or not a[3].strip(): continue
        fam[a[1]]=a[0]; d[a[1]][int(a[2])]=float(a[3])
    return d,fam
A,fam=load(sys.argv[1]); B,_=load(sys.argv[2])
per=collections.defaultdict(list)
print(f"{'inst':20s} {'fam':6s} {'champ':>8s} {'mine':>8s} {'diff%':>7s}  (mean over common seeds)")
for k in sorted(A, key=lambda x:(fam[x],x)):
    s=sorted(set(A[k])&set(B.get(k,{})))
    if not s: continue
    a=st.mean(A[k][i] for i in s); b=st.mean(B[k][i] for i in s)
    dp=100*(b/a-1); per[fam[k]].append(dp)
    print(f"{k:20s} {fam[k]:6s} {a:8.3f} {b:8.3f} {dp:+7.2f}")
for f,v in per.items(): print(f"FAMILY {f:6s} n={len(v):2d} mean diff {st.mean(v):+.2f}%  wins {sum(x>0 for x in v)}/{len(v)}")
