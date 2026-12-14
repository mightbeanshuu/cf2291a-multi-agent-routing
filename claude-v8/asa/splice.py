#!/usr/bin/env python3
# splice.py INST ANS CUTFRAC SECS BIN : keep ANS[c:] (c=CUTFRAC*n), re-solve the prefix ANS[:c] as a sub-instance (junction agent ANS[c] forced last),
# print full answer to stdout. Q of the junction agent carries Q_rest+G_suffix so log(Q+G) is exact; budget kept = B (scale), validity checked by scorer.
import sys,subprocess,os,numpy as np
inst,ans,cf,secs,binp=sys.argv[1],sys.argv[2],float(sys.argv[3]),sys.argv[4],sys.argv[5]
t=open(inst).read().split();n=int(t[0]);L0=int(t[1]);B=int(t[2])
ag=[t[3+4*i:7+4*i] for i in range(n)]
p=3+4*n;S=np.array(t[p:p+n*n],float).reshape(n,n);Ss=t[p:p+n*n];Rs=t[p+n*n:p+2*n*n];p+=2*n*n
m=int(t[p]);E=[(int(t[p+1+2*k])-1,int(t[p+2+2*k])-1) for k in range(m)];p+=1+2*m
lr=[(int(t[p+2*i]),int(t[p+2*i+1])) for i in range(n)]
a=[int(x)-1 for x in open(ans).read().split()]
c=int(cf*n);P=a[:c];j=a[c];rest=a[c+1:]
sub=P+[j];idx={x:k for k,x in enumerate(sub)};nn=len(sub)
Qrest=sum(float(ag[x][0]) for x in rest);Gs=sum(S[a[k],a[k+1]] for k in range(c,n-1))
out=['%d %d %d'%(nn,L0,B)]
for x in sub:
    q=float(ag[x][0])+(Qrest+Gs if x==j else 0)
    out.append('%.3f %s %s %s'%(q,ag[x][1],ag[x][2],ag[x][3]))
for M in (Ss,Rs):
    for x in sub: out.append(' '.join(M[x*n+y] for y in sub))
EE=[(idx[u],idx[v]) for u,v in E if u in idx and v in idx]
out.append(str(len(EE)))
for u,v in EE: out.append('%d %d'%(u+1,v+1))
for x in sub:
    if x==j: out.append('%d %d'%(nn,nn))
    else: out.append('%d %d'%(lr[x][0],min(lr[x][1],c)))
tmp='/private/tmp/claude-501/s/186097679983/scratchpad/asa/sub_%d.in'%os.getpid()
open(tmp,'w').write('\n'.join(out)+'\n')
env=dict(os.environ);env['ROUTE_SECONDS']=secs
r=subprocess.run([binp],stdin=open(tmp),capture_output=True,text=True,env=env).stdout.split()
os.remove(tmp)
sa=[sub[int(x)-1] for x in r]
assert sa[-1]==j, 'junction not last'
print(' '.join(str(x+1) for x in sa+rest))
