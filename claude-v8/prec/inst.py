import sys
def load(fn):
    tok=open(fn).read().split(); p=0
    def nx():
        nonlocal p; p+=1; return tok[p-1]
    n=int(nx()); L=int(nx()); B=int(nx())
    Q=[];O=[];PI=[];PO=[]
    for i in range(n): Q.append(float(nx())); O.append(int(nx())); PI.append(int(nx())); PO.append(int(nx()))
    S=[[float(nx()) for j in range(n)] for i in range(n)]
    R=[[float(nx()) for j in range(n)] for i in range(n)]
    m=int(nx()); E=[(int(nx())-1,int(nx())-1) for _ in range(m)]
    lr=[(int(nx())-1,int(nx())-1) for _ in range(n)]
    return dict(n=n,L=L,B=B,Q=Q,O=O,PI=PI,PO=PO,S=S,R=R,E=E,lr=lr)
def cost(I,order):
    c=0; t=I['L']
    for u in order: c+=I['PI'][u]*t+I['PO'][u]*I['O'][u]; t+=I['O'][u]
    return c
