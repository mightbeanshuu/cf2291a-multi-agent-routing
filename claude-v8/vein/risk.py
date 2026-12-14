import sys
exec(open('links.py').read().split("inst,ordf=")[0])
inst,ordf=sys.argv[1],sys.argv[2]
n,L0,B,Q,o,pin,pout,S,R,E,W=load(inst)
p=[int(x)-1 for x in open(ordf).read().split()]
G=sum(S[p[k]][p[k+1]] for k in range(n-1));lam=1/(Q+G);mu=0.002
# link value in S-units: S - (mu/lam) R
c=mu/lam
print(f"Q {Q:.0f} G {G:.0f} Q/(Q+G) {Q/(Q+G):.3f}  risk price c=mu(Q+G) = {c:.1f} S-units per unit R")
bins=[(50,70),(70,80),(80,90),(90,95),(95,101)]
for lo,hi in bins:
    rs=[R[a][b] for a in range(n) for b in range(n) if a!=b and lo<=S[a][b]<hi]
    if rs:
        rs.sort();print(f"  S in [{lo},{hi}): {len(rs)/n:.1f}/agent  R mean {sum(rs)/len(rs):.3f}  R q10 {rs[len(rs)//10]:.3f} q50 {rs[len(rs)//2]:.3f} q90 {rs[9*len(rs)//10]:.3f}")
lk=[(S[p[k]][p[k+1]],R[p[k]][p[k+1]]) for k in range(n-1)]
for lo,hi in bins:
    xs=[r for s,r in lk if lo<=s<hi]
    if xs:print(f"  champion links S in [{lo},{hi}): {len(xs)}  R mean {sum(xs)/len(xs):.3f}")
w=[s-c*r for s,r in lk];print(f"  champion link value w=S-cR mean {sum(w)/len(w):.1f}")
# best available w per agent (out) and its rank within the agent's list
best=[max(S[a][b]-c*R[a][b] for b in range(n) if b!=a) for a in range(n)]
print(f"  mean best out-w per agent {sum(best)/n:.1f}; mean 5th best {sum(sorted([S[a][b]-c*R[a][b] for b in range(n) if b!=a])[-5] for a in range(n))/n:.1f}")
