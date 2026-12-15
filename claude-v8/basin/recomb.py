"""recomb.py INST OUT parent1 parent2 ... : optimal multi-parent partition crossover.
State = (position k, prefix SET, last agent). Parents switch wherever their prefix sets coincide (cost, windows and
precedence are then exactly preserved). DP on the linearised objective, relinearised 3x, exact re-evaluation."""
import sys, math, random
sys.path.insert(0,'/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/basin')
from ana import load, comps
d=load(sys.argv[1]); out=sys.argv[2]; n=d['n']
par=[[int(x)-1 for x in open(f).read().split()] for f in sys.argv[3:]]
S=d['S'];R=d['R'];O=d['O'];pin=d['pin'];B=d['B'];L0=d['L0']
random.seed(1); Z=[random.getrandbits(64) for _ in range(n)]
# prefix hash before position k (k=0..n)
H=[]
for p in par:
    h=[0]; 
    for a in p: h.append(h[-1]^Z[a])
    H.append(h)
# nodes at level k (k agents placed): key (hash, last)
def pts(o):
    c=comps(d,o); U=c['Qs']+100*(n-1); return 100*(c['Qs']+c['G'])/U*math.exp(-c['cB']-0.002*c['E']), c
best=max(par,key=lambda o:pts(o)[0]); bp,bc=pts(best)
print("parents:", ["%.4f"%pts(p)[0] for p in par])
G0=bc['G']
for rnd in range(3):
    inv=1.0/(bc['Qs']+G0)
    # level 1
    cur={}  # (hash,last) -> (val, back)
    for pi,p in enumerate(par):
        a=p[0]; key=(H[pi][1],a); v=-(pin[a]*L0+d['pout'][a]*O[a])/B
        if key not in cur or cur[key][0]<v: cur[key]=(v,None,a)
    levels=[cur]
    # prefix O-sum by hash
    for k in range(1,n):
        nxt={}
        # group parents by prefix hash at k
        byh={}
        for pi,p in enumerate(par): byh.setdefault(H[pi][k],set()).add(p[k])
        osum={}
        for pi,p in enumerate(par): osum[H[pi][k]]=sum(O[a] for a in p[:k]) if H[pi][k] not in osum else osum[H[pi][k]]
        for (h,x),(v,_,_) in cur.items():
            for y in byh.get(h,()):
                nv=v+S[x][y]*inv-0.002*R[x][y]-(pin[y]*(L0+osum[h])+d['pout'][y]*O[y])/B
                key=(h^Z[y],y)
                if key not in nxt or nxt[key][0]<nv: nxt[key]=(nv,(h,x),y)
        cur=nxt; levels.append(cur)
    # backtrack best
    key=max(cur,key=lambda kk:cur[kk][0]); o=[]
    for k in range(n-1,-1,-1):
        v,bk,y=levels[k][key]; o.append(y); key=bk
    o.reverse()
    p_,c_=pts(o)
    print("round",rnd,"child %.5f G %.1f cost/B %.5f E %.2f  nodes/level ~%d"%(p_,c_['G'],c_['cB'],c_['E'],sum(len(l) for l in levels)//n))
    if p_>bp: bp,best=p_,o
    G0=c_['G']
# validate
pos={a:i for i,a in enumerate(best)}
ok=all(d['W'][a][0]<=pos[a]+1<=d['W'][a][1] for a in range(n)) and all(pos[u]<pos[v] for u,v in d['E']) and sorted(best)==list(range(n))
open(out,'w').write(" ".join(str(a+1) for a in best)+"\n")
print("best %.5f valid %s"%(bp,ok))
