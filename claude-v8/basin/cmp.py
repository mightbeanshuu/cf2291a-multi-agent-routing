import sys, math
sys.path.insert(0,'/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/basin')
from ana import load, comps
d=load(sys.argv[1]); n=d['n']
sm=sorted(range(n),key=lambda a:d['O'][a]/d['pin'][a]); rk={a:i for i,a in enumerate(sm)}
csm=comps(d,sm)['cB']
rows=[]
for fn in sys.argv[2:]:
    o=[int(x)-1 for x in open(fn).read().split()]
    c=comps(d,o); U=c['Qs']+100*(n-1)
    pts=100*(c['Qs']+c['G'])/U*math.exp(-c['cB']-0.002*c['E'])
    dev=[abs(i-rk[a]) for i,a in enumerate(o)]
    links=set((o[i],o[i+1]) for i in range(n-1))
    rows.append((fn,o,links))
    if len(rows)==1: base_c=c
    else:
        dG=math.log(c['Qs']+c['G'])-math.log(c['Qs']+base_c['G']); dC=-(c['cB']-base_c['cB']); dE=-0.002*(c['E']-base_c['E'])
        print("   delta f vs first: total %+.5f = G %+.5f  cost %+.5f  risk %+.5f"%(dG+dC+dE,dG,dC,dE))
    print("%-34s pts %.5f G %.1f (S/link %.2f) E %.2f (R/link %.4f) cost/B %.5f regret %.5f dev mean %.1f p90 %d max %d"%(
        fn.split('/')[-1],pts,c['G'],c['G']/(n-1),c['E'],c['E']/(n-1),c['cB'],c['cB']-csm,sum(dev)/n,sorted(dev)[int(.9*n)],max(dev)))
if len(rows)>1:
    base=rows[0]
    for fn,o,l in rows[1:]:
        print("common links with %s: %d / %d"%(base[0].split('/')[-1],len(l&base[2]),n-1))
