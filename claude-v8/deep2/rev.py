# reversed instance: O'=pin, pin'=O, S'=S^T, R'=R^T, edges reversed, windows mirrored; cost of reversed order == cost of order (up to constant)
import sys
t=open(sys.argv[1]).read().split(); it=iter(t); nx=lambda: next(it)
n=int(nx()); L0=int(nx()); B=int(nx())
ag=[(nx(),int(nx()),int(nx()),int(nx())) for _ in range(n)]
S=[[nx() for _ in range(n)] for _ in range(n)]; R=[[nx() for _ in range(n)] for _ in range(n)]
m=int(nx()); E=[(int(nx()),int(nx())) for _ in range(m)]
W=[(int(nx()),int(nx())) for _ in range(n)]
Korig=sum(L0*p+po*o for q,o,p,po in ag)
# new: O'=p, pin'=max(o,1)?? pin' must equal o for exactness; keep o (may be 0)
Knew=sum(0*o+po*p for q,o,p,po in ag)
out=[]
out.append('%d %d %d'%(n,0,B-Korig+Knew))
for q,o,p,po in ag: out.append('%s %d %d %d'%(q,p,o,po))
for a in range(n): out.append(' '.join(S[b][a] for b in range(n)))
for a in range(n): out.append(' '.join(R[b][a] for b in range(n)))
out.append(str(m))
for u,v in E: out.append('%d %d'%(v,u))
# windows: check 0- or 1-based
for l,r in W: out.append('%d %d'%(n+1-r,n+1-l) if min(x for w in W for x in w)>=1 else '%d %d'%(n-1-r,n-1-l))
open(sys.argv[2],'w').write('\n'.join(out)+'\n')
