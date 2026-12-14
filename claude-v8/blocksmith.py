import sys, math
f, wit = sys.argv[1], sys.argv[2]
t = open(f).read().split(); n = int(t[0]); L = int(t[1]); B = int(t[2])
q=[float(t[3+4*i]) for i in range(n)]; o=[int(t[4+4*i]) for i in range(n)]; pi=[int(t[5+4*i]) for i in range(n)]; po=[int(t[6+4*i]) for i in range(n)]
k=3+4*n; S=[[float(t[k+i*n+j]) for j in range(n)] for i in range(n)]; k+=n*n; R=[[float(t[k+i*n+j]) for j in range(n)] for i in range(n)]; k+=n*n
m=int(t[k]); k+=1+2*m; win=[(int(t[k+2*i])-1,int(t[k+2*i+1])-1) for i in range(n)]
a=[int(x)-1 for x in open(wit).read().split()]
Q=sum(q); U=Q+100*(n-1)
def ev(a):
    tok=L;c=0;g=0;e=0
    for i,u in enumerate(a):
        c+=pi[u]*tok+po[u]*o[u];tok+=o[u]
        if i: g+=S[a[i-1]][u]; e+=R[a[i-1]][u]
    viol=sum(1 for i,u in enumerate(a) if not(win[u][0]<=i<=win[u][1]))
    sc=100*(Q+g)/U*math.exp(-c/B-0.002*e)
    return c/B,g,e,viol,sc
print('planted', ['%.4g'%x for x in ev(a)])
for Lp in (5,10,20,45,90):
    pieces=[a[i:i+Lp] for i in range(0,n,Lp)]
    pieces.sort(key=lambda P: sum(o[u] for u in P)/sum(pi[u] for u in P))
    b=[u for P in pieces for u in P]
    print('Lp',Lp, ['%.4g'%x for x in ev(b)])
