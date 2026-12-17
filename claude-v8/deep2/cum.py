import sys,math
sys.path.insert(0,'/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/basin')
from ana import load, comps
d=load(sys.argv[1]); n=d['n']; S=d['S']; R=d['R']; O=d['O']; pin=d['pin']; B=d['B']
def prof(o,GQ):
    # cumulative f along positions: link value + exact cost of placed prefix + Smith LB of remainder (the beam's 'val - cost')
    res=[];T=d['L0'];c=0;lv=0;placed=set()
    rem=sorted(range(n),key=lambda a:O[a]/pin[a])
    for k,a in enumerate(o):
        c+=pin[a]*T;T+=O[a];placed.add(a)
        if k: lv+=S[o[k-1]][a]/GQ-0.002*R[o[k-1]][a]
        if k%45==44 or k==n-1:
            T2=T;cl=0
            for b in rem:
                if b not in placed: cl+=pin[b]*T2;T2+=O[b]
            res.append(lv-(c+cl)/B)
    return res
A=[int(x)-1 for x in open(sys.argv[2]).read().split()]
Bo=[int(x)-1 for x in open(sys.argv[3]).read().split()]
cA=comps(d,A);GQ=cA['Qs']+cA['G']
pa=prof(A,GQ);pb=prof(Bo,GQ)
cp=0
while cp<n and A[cp]==Bo[cp]: cp+=1
print('common prefix',cp)
print('cum (B-A) per 45 positions:',' '.join('%+.4f'%(b-a) for a,b in zip(pa,pb)))
# set difference along depth
print('setdiff at k:',' '.join(str(len(set(A[:k])^set(Bo[:k]))//2) for k in range(45,n,45)))
