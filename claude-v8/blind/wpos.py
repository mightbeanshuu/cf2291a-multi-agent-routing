import sys
d=open(sys.argv[1]).read().split()
n=int(d[0]);p=3+4*n
A=[(float(d[3+4*i]),int(d[4+4*i]),int(d[5+4*i])) for i in range(n)]
Q=sum(a[0] for a in A)
S=[[float(d[p+i*n+j]) for j in range(n)] for i in range(n)];p+=n*n
R=[[float(d[p+i*n+j]) for j in range(n)] for i in range(n)];p+=n*n
perm=[int(x)-1 for x in open(sys.argv[2]).read().split()]
G=sum(S[perm[k]][perm[k+1]] for k in range(n-1)); rho=0.002*(Q+G)
w=[S[perm[k]][perm[k+1]]-rho*R[perm[k]][perm[k+1]] for k in range(n-1)]
m=len(w)
print("w by decile:", [round(sum(w[m*t//10:m*(t+1)//10])/(m*(t+1)//10-m*t//10),1) for t in range(10)])
order=sorted(range(n),key=lambda i:A[i][1]/A[i][2]); rk={a:k for k,a in enumerate(order)}
disp=[k-rk[a] for k,a in enumerate(perm)]
print("mean|disp| by decile:", [round(sum(abs(x) for x in disp[n*t//10:n*(t+1)//10])/(n//10),1) for t in range(10)])
