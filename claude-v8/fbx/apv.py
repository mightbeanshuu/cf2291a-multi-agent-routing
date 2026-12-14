# apv.py INSTANCE ADUMP STATEDUMP : re-score dumped beam states (first of each level = oracle state) with the exact residual assignment value
import sys, numpy as np, struct
from tr import load
from hung import lsa
n,B,Q,o,p,S,R,sm=load(sys.argv[1])
raw=open(sys.argv[2],'rb').read(); nn,D=struct.unpack('ii',raw[:8]); alpha=struct.unpack('d',raw[8:16])[0]
A=np.frombuffer(raw[16:],dtype=np.float32).reshape(n,n).astype(float); A[A<-1e6]=-1.0
def apval(x,tails,heads):
    F=list(range(x+1,n)); nt=len(tails); nh=len(heads); m=nt+len(F)+1
    M=np.full((m,m),-1.0)
    rows=tails+F; cols=heads+F
    M[:m-1,:m-1]=A[np.ix_(rows,cols)]
    M[:nt,:nh]=-1.0
    for i in range(len(F)): M[nt+i,nh+i]=-1.0
    M[m-1,:m-1]=0; M[:m-1,m-1]=0; M[m-1,m-1]=-1.0
    r,c=lsa(-M); return M[r,c].sum()
lev=None
for line in open(sys.argv[3]):
    t=line.split()
    if t[0]=='L':
        if lev is not None: report()
        x=int(t[1]); al=float(t[3]); lev=x; st=[]
        def report():
            st0=st[0]; sc=np.array([s[0] for s in st]); ap=np.array([s[1] for s in st]); nf=np.array([s[2] for s in st]); apb=np.array([s[3] for s in st])
            print("x %3d oracle: beam-score rank %2d/%d (gap to top %6.1f) | AP-score rank %2d (gap %6.1f) | AP+bridge rank %2d (gap %6.1f) | nf oracle %d, others mean %.1f ; spread of others: beam %.1f AP %.1f"%(lev,(sc[1:]>sc[0]).sum(),len(st)-1,(sc[0]-sc[1:].max())/al,(ap[1:]>ap[0]).sum(),(ap[0]-ap[1:].max())/al,(apb[1:]>apb[0]).sum(),(apb[0]-apb[1:].max())/al,nf[0],nf[1:].mean(),sc[1:].std()/al,ap[1:].std()/al))
        continue
    sc,val,cst,br,nf=float(t[1]),float(t[2]),float(t[3]),float(t[4]),int(t[5]); fr=np.array(t[6:],float).reshape(nf,4)
    v=apval(lev,[int(a) for a in fr[:,1]],[int(a) for a in fr[:,0]])
    st.append((sc,val-cst/B+v,nf,val-cst/B+v-br))
report()
