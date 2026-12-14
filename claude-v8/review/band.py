import sys
def rd(path):
    t=open(path).read().split(); p=0
    def nx():
        nonlocal p; p+=1; return t[p-1]
    n=int(nx()); L=int(nx()); B=int(nx())
    Q=[];o=[];pin=[];pout=[]
    for i in range(n):
        Q.append(float(nx())); o.append(int(nx())); pin.append(int(nx())); pout.append(int(nx()))
    S=[[float(nx()) for _ in range(n)] for _ in range(n)]
    R=[[float(nx()) for _ in range(n)] for _ in range(n)]
    m=int(nx()); E=[(int(nx())-1,int(nx())-1) for _ in range(m)]
    W=[(int(nx())-1,int(nx())-1) for _ in range(n)]
    return n,L,B,Q,o,pin,pout,S,R,E,W
import functools
inp,outp=sys.argv[1],sys.argv[2]
n,L,B,Q,o,pin,pout,S,R,E,W=rd(inp)
order=[int(x)-1 for x in open(outp).read().split()]
sm=sorted(range(n),key=functools.cmp_to_key(lambda a,b:(o[a]*pin[b]>o[b]*pin[a])-(o[a]*pin[b]<o[b]*pin[a]) or 0))
# stable by index for ties: python sort is stable with cmp equal
rk=[0]*n
for i,a in enumerate(sm): rk[a]=i
placed=[False]*n
cs=[]
for k,a in enumerate(order):
    c=sum(1 for b in range(n) if not placed[b] and rk[b]<rk[a])
    cs.append(c); placed[a]=True
cs2=sorted(cs)
print(inp.split('/')[-2]+'/'+inp.split('/')[-1], 'n',n,'max',max(cs),'top5',cs2[-5:],'>=64:',sum(c>=64 for c in cs),'>=100:',sum(c>=100 for c in cs))
