#!/usr/bin/env python3
# rev.py IN OUT : mirrored instance (order reversed): O'=pin, pin'=O, pout'=1, S'=S^T, R'=R^T, edges reversed, windows mirrored;
# L0' chosen so the constant cost part matches, B' = B + (constant mismatch) -> identical feasibility, objective equal up to ~1e-7.
import sys
t=open(sys.argv[1]).read().split();n=int(t[0]);L0=int(t[1]);B=int(t[2])
ag=[t[3+4*i:7+4*i] for i in range(n)]
Q=[a[0] for a in ag];O=[int(a[1]) for a in ag];P=[int(a[2]) for a in ag];PO=[int(a[3]) for a in ag]
p=3+4*n;S=t[p:p+n*n];R=t[p+n*n:p+2*n*n];p+=2*n*n;m=int(t[p]);E=[(t[p+1+2*k],t[p+2+2*k]) for k in range(m)];p+=1+2*m
lr=[(int(t[p+2*i]),int(t[p+2*i+1])) for i in range(n)]
const=L0*sum(P)+sum(PO[i]*O[i] for i in range(n))
sO=sum(P)  # new O = P
L0n=max(1,round((const-sum(O))/sO))   # pout'=1 -> sum(pout'*O') = sum(P)... careful: pout'*O' = 1*P
constn=L0n*sum(O)+sum(P)  # L0'*sum(pin') + sum(pout'*O') with pin'=O, O'=P
Bn=B+(constn-const)
with open(sys.argv[2],'w') as f:
    f.write('%d %d %d\n'%(n,L0n,Bn))
    for i in range(n): f.write('%s %d %d 1\n'%(Q[i],P[i],O[i]))
    for M in (S,R):
        for i in range(n): f.write(' '.join(M[j*n+i] for j in range(n))+'\n')
    f.write('%d\n'%m)
    for u,v in E: f.write('%s %s\n'%(v,u))
    for i in range(n): f.write('%d %d\n'%(n+1-lr[i][1],n+1-lr[i][0]))
