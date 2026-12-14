# anat.py INST ORDER: Smith-rank displacement and link-span stats
import sys, math
f = open(sys.argv[1]).read().split(); it = iter(f)
n = int(next(it)); L0 = int(next(it)); B = int(next(it))
Q=[];O=[];PI=[];PO=[]
for i in range(n): Q.append(float(next(it))); O.append(int(next(it))); PI.append(int(next(it))); PO.append(int(next(it)))
S=[[float(next(it)) for j in range(n)] for i in range(n)]
R=[[float(next(it)) for j in range(n)] for i in range(n)]
p=[int(x)-1 for x in open(sys.argv[2]).read().split()]
so=sorted(range(n), key=lambda a: (O[a]/PI[a] if PI[a] else 1e18, a))
rk=[0]*n
for i,a in enumerate(so): rk[a]=i
disp=[abs(k-rk[p[k]]) for k in range(n)]
span=[abs(rk[p[k]]-rk[p[k+1]]) for k in range(n-1)]
def q(v, x): v=sorted(v); return v[int(x*(len(v)-1))]
print('disp mean %.1f p50 %d p90 %d max %d' % (sum(disp)/n, q(disp,.5), q(disp,.9), max(disp)))
print('span mean %.1f p50 %d p90 %d max %d' % (sum(span)/len(span), q(span,.5), q(span,.9), max(span)))
fw=sum(1 for k in range(n-1) if rk[p[k+1]]>rk[p[k]]); print('forward links %d/%d' % (fw, n-1))
# successor rank among band
D=sum(Q)+sum(S[p[k]][p[k+1]] for k in range(n-1)); lam=.002*D
print('S/link %.2f R/link %.3f lam %.1f' % (sum(S[p[k]][p[k+1]] for k in range(n-1))/(n-1), sum(R[p[k]][p[k+1]] for k in range(n-1))/(n-1), lam))
# regret vs Smith order
ctx=L0;C=0
for a in p: C+=PI[a]*ctx+PO[a]*O[a]; ctx+=O[a]
ctx=L0;Cs=0
for a in so: Cs+=PI[a]*ctx+PO[a]*O[a]; ctx+=O[a]
print('cost/B %.4f smith/B %.4f regret/B %.4f' % (C/B, Cs/B, (C-Cs)/B))
