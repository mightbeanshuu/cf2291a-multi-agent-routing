# midsub.py make INSTANCE ORDER I J OUTINST : exact sub-instance for positions [I,J) (0-based) of ORDER: first and last agent of the window stay fixed
#   (windows [1,1] and [m,m]); L0' = L0 + O-mass before I; sum Q' = Qtot + G outside the window links; B unchanged (cost of everything outside is constant).
# midsub.py splice INSTANCE ORDER I J SUBOUT OUT
import sys
def main():
    mode=sys.argv[1];inst=sys.argv[2];order=[int(x)-1 for x in open(sys.argv[3]).read().split()];I=int(sys.argv[4]);J=int(sys.argv[5])
    t=open(inst).read().split();n=int(t[0]);L0=int(t[1]);B=int(t[2])
    A=[t[3+4*i:7+4*i] for i in range(n)];p=3+4*n
    S=[t[p+i*n:p+(i+1)*n] for i in range(n)];p+=n*n
    R=[t[p+i*n:p+(i+1)*n] for i in range(n)];p+=n*n
    m=int(t[p]);p+=1;E=[(int(t[p+2*i])-1,int(t[p+2*i+1])-1) for i in range(m)];p+=2*m
    W=[(int(t[p+2*i]),int(t[p+2*i+1])) for i in range(n)]
    sub=order[I:J];ns=len(sub);idx={a:i for i,a in enumerate(sub)}
    if mode=='make':
        L0s=L0+sum(int(A[a][1]) for a in order[:I])
        Qtot=sum(float(A[a][0]) for a in range(n));Gout=sum(float(S[order[k]][order[k+1]]) for k in range(n-1) if not (I<=k<J-1))
        qv=(Qtot+Gout)/ns;out=[f"{ns} {L0s} {B}"]
        for a in sub:out.append(f"{qv:.6f} {A[a][1]} {A[a][2]} {A[a][3]}")
        for a in sub:out.append(' '.join(S[a][b] for b in sub))
        for a in sub:out.append(' '.join(R[a][b] for b in sub))
        es=[(idx[u],idx[v]) for u,v in E if u in idx and v in idx];out.append(str(len(es)));out+=[f"{u+1} {v+1}" for u,v in es]
        for i,a in enumerate(sub):
            if i==0:out.append("1 1")
            elif i==ns-1:out.append(f"{ns} {ns}")
            else:
                l,r=W[a];out.append(f"{max(2,l-I)} {min(ns-1,r-I)}")
        open(sys.argv[6],'w').write('\n'.join(out)+'\n')
    else:
        so=[int(x)-1 for x in open(sys.argv[6]).read().split()]
        full=order[:I]+[sub[i] for i in so]+order[J:]
        assert sorted(full)==list(range(n)) and full[I]==order[I] and full[J-1]==order[J-1]
        open(sys.argv[7],'w').write(' '.join(str(a+1) for a in full)+'\n')
main()
