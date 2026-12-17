import sys,math
sys.path.insert(0,'/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/basin')
from ana import load, comps
d=load(sys.argv[1]); n=d['n']; S=d['S']; R=d['R']
# clusters: union-find on S>=55 both directions
p=list(range(n))
def f(x):
    while p[x]!=x: p[x]=p[p[x]]; x=p[x]
    return x
for a in range(n):
    for b in range(n):
        if a!=b and S[a][b]>=55: p[f(a)]=f(b)
cl=[f(a) for a in range(n)]
ids={c:i for i,c in enumerate(sorted(set(cl)))}; cl=[ids[c] for c in cl]
from collections import Counter
print('clusters',len(ids),sorted(Counter(cl).values()))
sm=sorted(range(n),key=lambda a:d['O'][a]/d['pin'][a]); rk={a:i for i,a in enumerate(sm)}
for fn in sys.argv[2:]:
    o=[int(x)-1 for x in open(fn).read().split()]
    c=comps(d,o); U=c['Qs']+100*(n-1)
    pts=100*(c['Qs']+c['G'])/U*math.exp(-c['cB']-0.002*c['E'])
    runs=1+sum(1 for i in range(n-1) if cl[o[i]]!=cl[o[i+1]])
    intra=[S[o[i]][o[i+1]] for i in range(n-1) if cl[o[i]]==cl[o[i+1]]]
    cross=[S[o[i]][o[i+1]] for i in range(n-1) if cl[o[i]]!=cl[o[i+1]]]
    ri=[R[o[i]][o[i+1]] for i in range(n-1) if cl[o[i]]==cl[o[i+1]]]
    rc=[R[o[i]][o[i+1]] for i in range(n-1) if cl[o[i]]!=cl[o[i+1]]]
    rl=[]; cur=1
    for i in range(n-1):
        if cl[o[i]]==cl[o[i+1]]: cur+=1
        else: rl.append(cur); cur=1
    rl.append(cur)
    print('%-28s pts %.4f runs %d intra S %.1f R %.3f cross S %.1f R %.3f cost/B %.4f runlen hist'%(fn.split('/')[-1],pts,runs,sum(intra)/len(intra),sum(ri)/len(ri),sum(cross)/max(1,len(cross)),sum(rc)/max(1,len(rc)),c['cB']), sorted(Counter(rl).items())[:12])
