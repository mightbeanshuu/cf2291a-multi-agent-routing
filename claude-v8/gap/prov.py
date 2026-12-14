#!/usr/bin/env python3
# prov.py INST ORDER [D2=200] : where do chosen successors sit among the candidates the beam scans?
import sys,numpy as np
inst,ordf=sys.argv[1],sys.argv[2];D2=int(sys.argv[3]) if len(sys.argv)>3 else 200
t=open(inst).read().split();n=int(t[0]);L=int(t[1]);B=int(t[2]);p=3
q=np.zeros(n);o=np.zeros(n);pin=np.zeros(n);pout=np.zeros(n)
for i in range(n):q[i],o[i],pin[i],pout[i]=map(float,t[p:p+4]);p+=4
S=np.array(t[p:p+n*n],float).reshape(n,n);p+=n*n
R=np.array(t[p:p+n*n],float).reshape(n,n);p+=n*n
order=[int(x)-1 for x in open(ordf).read().split()][:n]
Q=q.sum();G=sum(S[order[k-1],order[k]] for k in range(1,n));kr=.002*(Q+G)
W=S-kr*R
sm=sorted(range(n),key=lambda a:(o[a]/pin[a],a));rk=np.empty(n,int);rk[sm]=np.arange(n)
unpl=np.ones(n,bool)
J=[];WR=[];WV=[];SR=[]
for k in range(n):
    a=order[k]
    cand=[x for x in sm if unpl[x]][:D2]
    j=cand.index(a) if a in cand else 999
    if k>0:
        l=order[k-1];ws=sorted(cand,key=lambda x:-W[l,x]);wr=ws.index(a) if a in ws else 999
        WR.append(wr);WV.append(W[l,a]);SR.append(S[l,a])
    J.append(j);unpl[a]=False
J=np.array(J);WR=np.array(WR);WV=np.array(WV);SR=np.array(SR)
print('n',n,'kr %.1f'%kr,'meanS %.1f meanW %.1f'%(SR.mean(),WV.mean()))
for th in (0,1,2,4,8,16):print(' pos among unplaced <=%d: %.3f'%(th,(J<=th).mean()))
for th in (0,2,5,10,20,30,50):print(' W-rank of chosen among scanned <=%d: %.3f'%(th,(WR<=th).mean()))
print(' chosen with S<50: %d ; with W<0: %d'%((SR<50).sum(),(WV<0).sum()))
both=[(WR[k-1]>30 and J[k]>8) for k in range(1,n)];print(' neither Wrank<=30 nor pos<=8: %d'%sum(both))
# static list coverage
for K in (12,16,24,32,48):
    for P0 in (4,8,16):
        miss=0
        unpl=np.ones(n,bool)
        for k in range(n):
            a=order[k]
            cand=[x for x in sm if unpl[x]]
            ok=a in cand[:P0]
            if k>0 and not ok:
                l=order[k-1];band=[x for x in range(n) if x!=l and abs(rk[x]-rk[l])<=D2]
                top=sorted(band,key=lambda x:-W[l,x])[:K];ok=a in top
            if k>0 and not ok:miss+=1
            unpl[a]=False
        print(' static K=%d P0=%d miss %d'%(K,P0,miss))
