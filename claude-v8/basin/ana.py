import sys, math
def load(fn):
    t=open(fn).read().split(); p=0
    n=int(t[0]);L0=int(t[1]);B=int(t[2]);p=3
    Q=[];O=[];pin=[];pout=[]
    for i in range(n):
        Q.append(float(t[p]));O.append(int(t[p+1]));pin.append(int(t[p+2]));pout.append(int(t[p+3]));p+=4
    S=[[float(t[p+i*n+j]) for j in range(n)] for i in range(n)];p+=n*n
    R=[[float(t[p+i*n+j]) for j in range(n)] for i in range(n)];p+=n*n
    m=int(t[p]);p+=1;E=[]
    for i in range(m): E.append((int(t[p])-1,int(t[p+1])-1));p+=2
    W=[(int(t[p+2*i]),int(t[p+2*i+1])) for i in range(n)]
    return dict(n=n,L0=L0,B=B,Q=Q,O=O,pin=pin,pout=pout,S=S,R=R,E=E,W=W)
def cost(d,o):
    c=0;ctx=d['L0']
    for a in o: c+=d['pin'][a]*ctx+d['pout'][a]*d['O'][a]; ctx+=d['O'][a]
    return c
def comps(d,o):
    G=sum(d['S'][o[i]][o[i+1]] for i in range(len(o)-1)); E=sum(d['R'][o[i]][o[i+1]] for i in range(len(o)-1))
    c=cost(d,o); Qs=sum(d['Q'])
    return dict(G=G,E=E,cB=c/d['B'],f=math.log(Qs+G)-c/d['B']-0.002*E,Qs=Qs)
if __name__=="__main__":
    d=load(sys.argv[1]); n=d['n']
    o=[int(x)-1 for x in open(sys.argv[2]).read().split()]
    sm=sorted(range(n),key=lambda a:d['O'][a]/d['pin'][a])
    c=comps(d,o); cs=comps(d,sm)
    allS=[d['S'][i][j] for i in range(n) for j in range(n) if i!=j]; allS.sort()
    print("ours G %.1f E %.2f cost/B %.5f f %.6f Qs %.1f"%(c['G'],c['E'],c['cB'],c['f'],c['Qs']))
    print("smith(unconstrained) cost/B %.5f G %.1f"%(cs['cB'],cs['G']))
    print("S quantiles", [allS[int(len(allS)*q)] for q in (0.5,0.9,0.95,0.99,0.999)])
    adj=[d['S'][o[i]][o[i+1]] for i in range(n-1)]; adj.sort()
    print("our adj S quantiles", [adj[int(len(adj)*q)] for q in (0.01,0.1,0.25,0.5,0.75)])
    rk={a:i for i,a in enumerate(sm)}
    dev=[abs(i-rk[a]) for i,a in enumerate(o)]
    print("|pos-smithrank| mean %.1f max %d >20: %d"%(sum(dev)/n,max(dev),sum(1 for x in dev if x>20)))
