# raw score ignoring windows/precedence: rawsc.py INST ORDERFILE  (or MAP SOL for contracted)
import sys, math
tok=open(sys.argv[1]).read().split(); n=int(tok[0]); L=int(tok[1]); B=int(tok[2])
q=[float(tok[3+4*i]) for i in range(n)]; o=[int(tok[4+4*i]) for i in range(n)]; pin=[int(tok[5+4*i]) for i in range(n)]; po=[int(tok[6+4*i]) for i in range(n)]
b=3+4*n
def S(i,j): return float(tok[b+i*n+j])
def R(i,j): return float(tok[b+n*n+i*n+j])
if len(sys.argv)>3:
    frag=[list(map(int,l.split())) for l in open(sys.argv[2]).read().strip().split("\n")]
    a=[u for f in open(sys.argv[3]).read().split() for u in frag[int(f)-1]]
else: a=[int(v)-1 for v in open(sys.argv[2]).read().split()]
C=0;T=L;G=0;E=0
for k,u in enumerate(a):
    C+=pin[u]*T+po[u]*o[u]; T+=o[u]
    if k: G+=S(a[k-1],u); E+=R(a[k-1],u)
Q=sum(q); print(f"raw score {100*(Q+G)/(Q+100*(n-1))*math.exp(-C/B)*math.exp(-.002*E):.4f} C/B={C/B:.5f}")
