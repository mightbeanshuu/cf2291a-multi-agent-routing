# decomp.py: split log-score gap (LS - champion) into cost, G, E terms per instance (in % of score)
import sys,math,numpy as np
def load(f):
    t=open(f).read().split(); n=int(t[0]); L0=int(t[1]); B=int(t[2]); i=3
    Q=O=None; q=[];O=[];P=[];Po=[]
    for k in range(n): q.append(float(t[i]));O.append(int(t[i+1]));P.append(int(t[i+2]));Po.append(int(t[i+3])); i+=4
    S=np.array(t[i:i+n*n],float).reshape(n,n); i+=n*n; R=np.array(t[i:i+n*n],float).reshape(n,n)
    return n,L0,B,sum(q),O,P,Po,S,R
def ev(d,o):
    n,L0,B,Q,O,P,Po,S,R=d; ctx=L0; C=0
    for a in o: C+=P[a]*ctx+Po[a]*O[a]; ctx+=O[a]
    a=np.array(o[:-1]);b=np.array(o[1:])
    return C/B, S[a,b].sum(), R[a,b].sum(), Q
tot=np.zeros(3); rows=[]
A=sys.argv[1:]
for j in range(0,len(A),3):
    inst,ch,ls=A[j:j+3]
    d=load(inst)
    rd=lambda f:[int(x)-1 for x in open(f).read().split()]
    c1,g1,e1,Q=ev(d,rd(ch)); c2,g2,e2,_=ev(d,rd(ls))
    dc=-(c2-c1)*100; dg=math.log((Q+g2)/(Q+g1))*100; de=-0.002*(e2-e1)*100
    tot+=[dc,dg,de]; print('%-6s cost %+.2f%%  G %+.2f%%  E %+.2f%%  total %+.2f%%'%(inst.split('/')[-1][:-3],dc,dg,de,dc+dg+de))
k=len(sys.argv[1:])//3
print('MEAN   cost %+.2f%%  G %+.2f%%  E %+.2f%%  total %+.2f%%'%tuple(list(tot/k)+[tot.sum()/k]))
