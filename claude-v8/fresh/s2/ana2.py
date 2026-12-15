import sys, numpy as np
exec(open(__file__.replace('ana2.py','ana.py')).read().split("f=sys.argv[1]")[0])
f=sys.argv[1]; n,L0,B,A,S,R,E,W=load(f)
Q,O,pin,pout=A.T
order=np.argsort(O/pin,kind='stable')
Os=O[order];Ps=pin[order]
G=float(sys.argv[2]) if len(sys.argv)>2 else 39000
unit=G/B  # S-units per cost unit
# moving agent at smith index k forward by d (later): passes agents k+1..k+d, cost sum (O_k*pin_y - O_y*pin_k) for y passed (positive since rho_k<rho_y)
for d in [1,2,5,10,20,50,100]:
    vals=[]
    for k in range(n-d):
        c=(Os[k]*Ps[k+1:k+d+1]-Os[k+1:k+d+1]*Ps[k]).sum()
        vals.append(c*unit)
    vals=np.array(vals)
    print("move later by",d,"cost S-units median %.2f mean %.2f p90 %.2f"%(np.median(vals),vals.mean(),np.percentile(vals,90)))
# random order regret
rng=np.random.default_rng(1)
def cost(p):
    T=L0+np.concatenate([[0],np.cumsum(O[p])[:-1]]); return (pin[p]*T+pout[p]*O[p]).sum()
cs=cost(order)
print("smith C/B",cs/B,"random regret/B",np.mean([cost(rng.permutation(n))-cs for _ in range(5)])/B)
if len(sys.argv)>3:
    p=np.array(open(sys.argv[3]).read().split(),dtype=int)-1
    rk=np.empty(n,int);rk[order]=np.arange(n)
    print("sol regret/B",(cost(p)-cs)/B)
    li=list(zip(p[:-1],p[1:]))
    s=np.array([S[a,b] for a,b in li]);r=np.array([R[a,b] for a,b in li]);jump=np.array([rk[b]-rk[a] for a,b in li])
    print("avgS",s.mean(),"avgR",r.mean(),"value S-78R",(s-78*r).mean())
    print("rank jump quantiles",np.percentile(jump,[5,25,50,75,95]),"abs mean",np.abs(jump).mean())
    disp=np.arange(n)-rk[p]
    print("displacement |pos-smithrank| quantiles",np.percentile(np.abs(disp),[25,50,75,90,99]))
    v=s-78*r
    print("link value hist", np.histogram(v,bins=[-100,0,40,60,70,80,85,90,100])[0])
    # per-row best value
    off=~np.eye(n,dtype=bool); V=np.where(off,S-78*R,-1e9)
    bestout=V.max(1); 
    print("frac links that are the from-agent's top1/top3 out link", np.mean([V[a,b]>=np.sort(V[a])[-1] for a,b in li]), np.mean([V[a,b]>=np.sort(V[a])[-3] for a,b in li]))
