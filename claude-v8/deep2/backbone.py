import sys,glob,math
sys.path.insert(0,'/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/basin')
from ana import load, comps
inst=sys.argv[1]; d=load('../gap2/inst/%s.in'%inst); n=d['n']; S=d['S']; R=d['R']
sm=sorted(range(n),key=lambda a:d['O'][a]/d['pin'][a]); rk={a:i for i,a in enumerate(sm)}
fs=sorted(glob.glob('../gap2/out/base_%s_k*_s*.out'%inst))
sols=[]
for fn in fs:
    o=[int(x)-1 for x in open(fn).read().split()]
    if len(o)!=n: continue
    c=comps(d,o); pts=100*(c['Qs']+c['G'])/(c['Qs']+100*(n-1))*math.exp(-c['cB']-0.002*c['E'])
    sols.append((pts,fn.split('/')[-1],set((o[i],o[i+1]) for i in range(n-1))))
sols.sort(reverse=True)
for p,f,_ in sols: print('%.4f %s'%(p,f))
from collections import Counter
cnt=Counter(l for _,_,L in sols for l in L)
k=len(sols)
print('solutions',k)
for t in [k, k-1, (k*3)//4, k//2]:
    ls=[l for l,c in cnt.items() if c>=t]
    print('links in >=%d sols: %d'%(t,len(ls)), 'mean S %.1f R %.3f rkgap %.1f'%(sum(S[a][b] for a,b in ls)/max(1,len(ls)),sum(R[a][b] for a,b in ls)/max(1,len(ls)),sum(abs(rk[a]-rk[b]) for a,b in ls)/max(1,len(ls))))
# predictive: mutual-best style links
top=sols[0][2]
def val(a,b): return S[a][b]/36500-0.002*R[a][b]
bo={a:max((b for b in range(n) if b!=a),key=lambda b:val(a,b)) for a in range(n)}
bi={b:max((a for a in range(n) if a!=b),key=lambda a:val(a,b)) for b in range(n)}
mut=[(a,bo[a]) for a in range(n) if bi[bo[a]]==a]
print('mutual best links',len(mut),'in best sol',sum(1 for l in mut if l in top),'in all',sum(1 for l in mut if cnt[l]==k))
for gap in [10,20,40]:
    m2=[l for l in mut if abs(rk[l[0]]-rk[l[1]])<=gap]
    print(' gap<=%d: %d, in best %d, in all %d, in >=half %d'%(gap,len(m2),sum(1 for l in m2 if l in top),sum(1 for l in m2 if cnt[l]==k),sum(1 for l in m2 if cnt[l]>=k//2)))
