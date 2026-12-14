import sys,numpy as np
f,o=sys.argv[1],sys.argv[2]
t=open(f).read().split();n=int(t[0]);L=float(t[1]);B=float(t[2]);i=3+4*n
A=np.array(t[3:i],float).reshape(n,4);S=np.array(t[i:i+n*n],float).reshape(n,n);R=np.array(t[i+n*n:i+2*n*n],float).reshape(n,n)
p=[int(x)-1 for x in open(o).read().split()][:n]
q,O,pi,po=A.T
def cost(p):
    T=L+np.concatenate(([0],np.cumsum(O[p])[:-1]));return (pi[p]*T).sum()+(po[p]*O[p]).sum()
sm=list(np.argsort(O/pi,kind='stable'));rk=np.empty(n,int);rk[sm]=np.arange(n)
G=sum(S[p[k],p[k+1]] for k in range(n-1));E=sum(R[p[k],p[k+1]] for k in range(n-1));C=cost(p);Cs=cost(sm)
links=np.array([S[p[k],p[k+1]] for k in range(n-1)])
U=q.sum()+100*(n-1)
print('score %.4f G/U %.4f C/B %.4f Cs/B %.4f regret/B %.4f E %.1f  links>=50 %.3f >=90 %.3f meanS %.1f'%(100*(q.sum()+G)/U*np.exp(-C/B)*np.exp(-.002*E),(q.sum()+G)/U,C/B,Cs/B,(C-Cs)/B,E,(links>=50).mean(),(links>=90).mean(),links.mean()))
d=rk[p]-np.arange(n);print('rank displacement: mean|d| %.1f p90 %.1f max %d'%(np.abs(d).mean(),np.percentile(np.abs(d),90),np.abs(d).max()))
