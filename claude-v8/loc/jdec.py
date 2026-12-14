# joint per-test upper bound: lnUB = lnP + [AP(aS-.002R) - (aG-.002E)] + (C-Csm)/B   (constraints ignored -> loose on windowed/precedence)
import math,subprocess
exec(open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/loc/decomp.py').read().split('print("test')[0])
print("test  pts   | joint syn+risk room  cost room | UB pts  room pts  | AP G/(100(n-1)) AP .002E")
T=[0,0]
for i in range(1,26):
    f=f'{R}/benchmarks/mirror7/t{i:02d}.in'
    n,L0,B,Q,O,pin,pout,S,Rm,m,W=read(f)
    order=[int(x)-1 for x in open(f'{R}/claude-v8/loc/out/t{i:02d}.out').read().split()]
    G=sum(S[order[k],order[k+1]] for k in range(n-1));E=sum(Rm[order[k],order[k+1]] for k in range(n-1))
    C=cost(order,L0,O,pin,pout);Qs=Q.sum();U=Qs+100*(n-1);P=100*(Qs+G)/U*math.exp(-C/B)*math.exp(-.002*E)
    sm=sorted(range(n),key=lambda a:O[a]/pin[a]);Csm=cost(sm,L0,O,pin,pout)
    al=1/(Qs+G);V,Ga,Ea=map(float,subprocess.check_output(['./jb',f,str(al)]).split())
    dj=V-(al*G-.002*E);dc=(C-Csm)/B;ub=P*math.exp(dj+dc)
    T[0]+=P;T[1]+=ub-P
    print(f"t{i:02d} {P:6.2f} |  {100*dj:6.2f}%            {100*dc:5.2f}%   | {ub:6.2f}  {ub-P:5.2f}   | {Ga/(100*(n-1)):.3f}  {.002*Ea:.3f}")
print(f"total ours {T[0]:.2f}, loose UB room {T[1]:.2f} pts")
