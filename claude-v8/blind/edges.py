import sys,collections
d=open(sys.argv[1]).read().split()
n=int(d[0]);p=3+4*n
Q=sum(float(d[3+4*i]) for i in range(n))
S=[[float(d[p+i*n+j]) for j in range(n)] for i in range(n)];p+=n*n
R=[[float(d[p+i*n+j]) for j in range(n)] for i in range(n)];p+=n*n
perm=[int(x)-1 for x in open(sys.argv[2]).read().split()]
G=sum(S[perm[k]][perm[k+1]] for k in range(n-1)); rho=0.002*(Q+G)
w=[S[perm[k]][perm[k+1]]-rho*R[perm[k]][perm[k+1]] for k in range(n-1)]
print("rho",round(rho,1),"avg w",sum(w)/len(w))
print("w hist", sorted(collections.Counter(max(-2,int(x//10)) for x in w).items()))
# per node count of out edges with w>=85
c=[sum(1 for j in range(n) if j!=i and S[i][j]-rho*R[i][j]>=85) for i in range(n)]
print("avg #out w>=85:",sum(c)/n, "min",min(c))
c=[sum(1 for j in range(n) if j!=i and S[i][j]-rho*R[i][j]>=90) for i in range(n)]
print("avg #out w>=90:",sum(c)/n, "min",min(c))
