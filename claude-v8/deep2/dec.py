import sys,math
sys.path.insert(0,'/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/basin')
from ana import load, comps
d=load(sys.argv[1]); n=d['n']; S=d['S']; R=d['R']; O=d['O']; pin=d['pin']; B=d['B']
sm=sorted(range(n),key=lambda a:O[a]/pin[a]); rk={a:i for i,a in enumerate(sm)}
GQ=None
for fn in sys.argv[2:]:
    o=[int(x)-1 for x in open(fn).read().split()]
    c=comps(d,o); GQ=GQ or (c['Qs']+c['G'])
    # per decile link value in f units and cost regret contribution: cost of agent at pos k relative to its Smith-order cost
    T=d['L0'];cost=[]
    for a in o: cost.append(pin[a]*T); T+=O[a]
    T=d['L0'];cs={}
    for a in sm: cs[a]=pin[a]*T; T+=O[a]
    D=10; row=[]
    for q in range(D):
        lo=q*n//D; hi=(q+1)*n//D
        lv=sum(S[o[i]][o[i+1]]/GQ-0.002*R[o[i]][o[i+1]] for i in range(lo,min(hi,n-1)))
        rg=sum(cost[i]-cs[o[i]] for i in range(lo,hi))/B
        row.append('%+.4f/%.4f'%(lv,rg))
    print(fn.split('/')[-1][:22], ' '.join(row))
