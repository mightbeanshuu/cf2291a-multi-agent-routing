from pathlib import Path
HERE=Path(__file__).resolve().parent
s=(HERE/'collision-cache.h').read_text()
a='int ci=cpRemove(X,pl,q.t,p.cp,0),co=cpRemove(X,pl,q.t,p.cp,1);pm[id]-=fbHT*fbCollision*X.q*(ci+co);'
b='pm[id]-=fbHT*fbCollision*X.q*(p.cp.penalty[0]+p.cp.penalty[1])*(n-k-1.)/(n-k);'
assert s.count(a)==1;s=s.replace(a,b)
a=s.index('if(fbCollision>0&&k>=fbCollisionStart*n&&k+1<n){');b=s.index('uniq.clear();',a)
s=s[:a]+s[b:]
a='const double base=s.val-invB*(double)s.cost-pOff;'
b='const double base=s.val-invB*(double)s.cost-pOff-((fbCollision>0&&k>=fbCollisionStart*n)?fbHT*fbCollision*X.q*(s.cp.penalty[0]+s.cp.penalty[1])*(n-k-1.)/(n-k):0);'
assert s.count(a)==1;s=s.replace(a,b)
(HERE/'collision-parent.h').write_text(s)
(HERE/'collision-parent.cpp').write_text((HERE/'collision-cache.cpp').read_text().replace('collision-cache.h','collision-parent.h'))
