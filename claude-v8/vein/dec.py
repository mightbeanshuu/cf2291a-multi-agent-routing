import sys,math
exec(open(__file__.replace('dec.py','links.py')).read().split("inst,ordf=")[0])
inst=sys.argv[1];n,L0,B,Q,o,pin,pout,S,R,E,W=load(inst)
sm=sorted(range(n),key=lambda x:(o[x]/pin[x]) if pin[x] else 1e18)
def cost(p):
    t=L0;c=0
    for x in p:c+=pin[x]*t+pout[x]*o[x];t+=o[x]
    return c
Cs=cost(sm);U=Q+100*(n-1);rk={x:i for i,x in enumerate(sm)}
for f in sys.argv[2:]:
    p=[int(x)-1 for x in open(f).read().split()]
    G=sum(S[p[k]][p[k+1]] for k in range(n-1));Er=sum(R[p[k]][p[k+1]] for k in range(n-1));C=cost(p)
    pts=100*(Q+G)/U*math.exp(-C/B-.002*Er)
    disp=sum(abs(i-rk[x]) for i,x in enumerate(p))/n
    print(f"{f.split('/')[-1]:28s} pts {pts:.4f}  log(Q+G) {math.log(Q+G):.5f}  regret C/B {(C-Cs)/B:.5f}  .002E {.002*Er:.5f}  G/link {G/(n-1):.2f} E {Er:.1f} disp {disp:.1f}")
