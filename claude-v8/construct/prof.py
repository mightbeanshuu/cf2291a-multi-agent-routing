#!/usr/bin/env python3
# prof.py: H (w16) vs L (w1) answer profiles: objective split, shared links, Smith displacement
import math
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; D=ROOT+'/claude-v8/construct'
P=[l.split() for l in open(D+'/params.txt') if l.strip()]
def rd(path):
    t=open(path).read().split(); it=iter(t); nx=lambda: next(it)
    n=int(nx()); L0=int(nx()); B=int(nx()); Q=0; o=[];pi=[];po=[]
    for i in range(n): Q+=float(nx()); o.append(int(nx())); pi.append(int(nx())); po.append(int(nx()))
    S=[[float(nx()) for _ in range(n)] for _ in range(n)]; R=[[float(nx()) for _ in range(n)] for _ in range(n)]
    return n,L0,B,Q,o,pi,po,S,R
def ev(I,p):
    n,L0,B,Q,o,pi,po,S,R=I; c=0; tok=L0; G=0; E=0
    for k,u in enumerate(p):
        c+=pi[u]*tok+po[u]*o[u]; tok+=o[u]
        if k: G+=S[p[k-1]][u]; E+=R[p[k-1]][u]
    return G,E,c
tot=[0,0,0,0]
print('inst   n   dlogQG    d(-C/B)   d(-.002E)  total     E_L->E_H     shared%  disp_L disp_H')
for b,lam,g,W,path in P:
    try:
        H=[int(x)-1 for x in open(D+'/ref/%s_w16.out'%b).read().split()]; L=[int(x)-1 for x in open(D+'/ref/%s_w1.out'%b).read().split()]
    except FileNotFoundError: continue
    I=rd(ROOT+'/'+path+'.in'); n,L0,B,Q,o,pi,po,S,R=I
    gH,eH,cH=ev(I,H); gL,eL,cL=ev(I,L)
    a=math.log((Q+gH)/(Q+gL)); c=-(cH-cL)/B; r=-.002*(eH-eL)
    lk=lambda p:set(zip(p,p[1:])); sh=len(lk(H)&lk(L))/(n-1)
    sm=sorted(range(n),key=lambda u:(o[u]/pi[u],u)); rk={u:i for i,u in enumerate(sm)}
    disp=lambda p:sum(abs(k-rk[u]) for k,u in enumerate(p))/n
    print('%-6s %3d %+.5f  %+.5f  %+.5f  %+.5f  %6.1f->%6.1f  %5.1f   %5.1f  %5.1f'%(b,n,a,c,r,a+c+r,eL,eH,100*sh,disp(L),disp(H)))
    for i,x in enumerate((a,c,r,a+c+r)): tot[i]+=x
print('sum           %+.5f  %+.5f  %+.5f  %+.5f'%tuple(tot))
