import sys
d=open(sys.argv[1]).read().split()
n=int(d[0]);p=3+4*n
Q=sum(float(d[3+4*i]) for i in range(n))
S=[[float(d[p+i*n+j]) for j in range(n)] for i in range(n)];p+=n*n
R=[[float(d[p+i*n+j]) for j in range(n)] for i in range(n)];p+=n*n
perm=[int(x)-1 for x in open(sys.argv[2]).read().split()]
G=sum(S[perm[k]][perm[k+1]] for k in range(n-1)); E=sum(R[perm[k]][perm[k+1]] for k in range(n-1))
rho=float(sys.argv[3]) if len(sys.argv)>3 else 0.002*(Q+G)
print("G",round(G,1),"E",round(E,2),"wsum(rho=%.1f)"%rho, round(G-rho*E,1))
