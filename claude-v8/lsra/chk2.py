# chk2.py FILE : within-depth spread of AP* vs estimation error, and error vs broken count k
import sys, statistics as st
from collections import defaultdict
for f in sys.argv[1:]:
    L=[list(map(float,l.split())) for l in open(f)]; L=[l for l in L if l[4]<1e8]
    g=defaultdict(list)
    for l in L: g[int(l[0])].append(l)
    sdA=[];sdE=[];sdD=[];bias=defaultdict(list)
    for d,v in g.items():
        if len(v)<4: continue
        A=[x[4] for x in v]; E=[x[3]-x[4] for x in v]; Dd=[x[1]-x[4] for x in v]
        sdA.append(st.pstdev(A)); sdE.append(st.pstdev(E)); sdD.append(st.pstdev(Dd))
        mE=st.mean(E)
        for x in v: bias[int(x[7])].append(x[3]-x[4]-mE)
    print(f"{f}: within-depth sd(AP*) {st.mean(sdA):.1f} | sd(est-AP*) {st.mean(sdE):.1f} | sd(DS-AP*) {st.mean(sdD):.1f}")
    print("   est-AP* (depth-demeaned) by broken k: "+' '.join(f"k{k}:{st.mean(v):+.1f}(n{len(v)})" for k,v in sorted(bias.items()) if len(v)>=20))
