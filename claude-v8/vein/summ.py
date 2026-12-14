import sys
d={}
for l in open(sys.argv[1]):
    t=l.split()
    if len(t)==7:d[(t[1],t[3],t[5])]=float(t[6])
ks=sorted({k[2] for k in d},key=float)
for k in ks:
    if k=='0':continue
    diffs=[100*(d[(b,s,k)]/d[(b,s,'0')]-1) for (b,s,kk) in d if kk==k and (b,s,'0') in d]
    m=sum(diffs)/len(diffs);se=(sum((x-m)**2 for x in diffs)/(len(diffs)-1))**.5/len(diffs)**.5
    print(f"kappa {k}: mean {m:+.3f}% se {se:.3f} wins {sum(x>0 for x in diffs)}/{len(diffs)}")
print("base sum %.3f"%sum(v for (b,s,k),v in d.items() if k=='0'))
