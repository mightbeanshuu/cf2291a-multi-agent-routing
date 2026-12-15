import sys, numpy as np
def load(f):
    t=open(f).read().split(); p=0
    n=int(t[0]);L0=int(t[1]);B=int(t[2]);p=3
    A=np.array(t[p:p+4*n],dtype=float).reshape(n,4);p+=4*n
    S=np.array(t[p:p+n*n],dtype=float).reshape(n,n);p+=n*n
    R=np.array(t[p:p+n*n],dtype=float).reshape(n,n);p+=n*n
    m=int(t[p]);p+=1
    E=np.array(t[p:p+2*m],dtype=int).reshape(m,2)-1;p+=2*m
    W=np.array(t[p:p+2*n],dtype=int).reshape(n,2);p+=2*n
    return n,L0,B,A,S,R,E,W
f=sys.argv[1]
n,L0,B,A,S,R,E,W=load(f)
Q,O,pin,pout=A.T
print("n",n,"L0",L0,"B",B,"Q",Q.sum(),"m",len(E))
off=~np.eye(n,dtype=bool)
s=S[off]; r=R[off]
print("S quantiles",np.percentile(s,[50,75,90,95,98,99,99.5]))
print("frac S>=90",(s>=90).mean(),"S>=50",(s>=50).mean(), "S==0",(s==0).mean())
print("R quantiles",np.percentile(r,[1,5,25,50,75]))
strong=(S>=90)&off
print("out-deg strong mean",strong.sum(1).mean(),"min",strong.sum(1).min(),"in-deg min",strong.sum(0).min())
print("corr S,R among strong",np.corrcoef(S[strong],R[strong])[0,1], "corr S_ij S_ji",np.corrcoef(S[off],S.T[off])[0,1])
w=W[:,1]-W[:,0]
print("window width quantiles",np.percentile(w,[5,25,50,75,95]), "full",(w>=n-1).mean())
rank=np.argsort(np.argsort(O/pin))
# smith cost
order=np.argsort(O/pin)
T=L0+np.concatenate([[0],np.cumsum(O[order])[:-1]])
C=(pin[order]*T+pout[order]*O[order]).sum()
print("smith cost/B",C/B)
# window center vs smith rank
cen=(W[:,0]+W[:,1])/2-1
print("corr window centre vs smith rank",np.corrcoef(cen,rank)[0,1])
# value per strong link ~ S-78R
v=S-78*R
print("best out link value per row mean", np.where(off,v,-1e9).max(1).mean(), "9th best", np.sort(np.where(off,v,-1e9),1)[:,-9].mean())
