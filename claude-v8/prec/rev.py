#!/usr/bin/env python3
# rev.py IN OUT : reversed instance (order reversed): S,R transposed, edges reversed, windows mirrored, O'=pin, pin'=O, L0'=0, constant cost folded into pout' of one agent
import sys
tok=open(sys.argv[1]).read().split(); p=0
def nx():
    global p; p+=1; return tok[p-1]
n=int(nx()); L=int(nx()); B=int(nx())
Q=[];O=[];PI=[];PO=[]
for i in range(n): Q.append(nx()); O.append(int(nx())); PI.append(int(nx())); PO.append(int(nx()))
S=[[nx() for j in range(n)] for i in range(n)]
R=[[nx() for j in range(n)] for i in range(n)]
m=int(nx()); E=[(nx(),nx()) for _ in range(m)]
lr=[(int(nx()),int(nx())) for _ in range(n)]
K=L*sum(PI)+sum(a*b for a,b in zip(PO,O))
# pick agent with largest pin (=O') to carry K
x=max(range(n),key=lambda i:PI[i]); pz=[0]*n; pz[x]=K//PI[x]; Kp=pz[x]*PI[x]
B2=B-K+Kp
w=[]
w.append('%d 0 %d'%(n,B2))
for i in range(n): w.append('%s %d %d %d'%(Q[i],PI[i],O[i],pz[i]))
for i in range(n): w.append(' '.join(S[j][i] for j in range(n)))
for i in range(n): w.append(' '.join(R[j][i] for j in range(n)))
w.append(str(m))
for u,v in E: w.append('%s %s'%(v,u))
for l,r in lr: w.append('%d %d'%(n+1-r,n+1-l))
open(sys.argv[2],'w').write('\n'.join(w)+'\n')
