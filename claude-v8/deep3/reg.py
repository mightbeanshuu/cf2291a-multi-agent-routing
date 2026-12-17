import sys,numpy as np
# reg.py FILE... : per dump (inst,depth): corr of key and of refit linear combos with the width-32 rollout value
for fn in sys.argv[1:]:
    A=np.array([[float(x) for x in l.split()] for l in open(fn)])
    if not len(A): continue
    k,i,val,cI,cB,h0,h1,mr,last,mx,holes,lag,r=A.T
    s=r>-1e299; s&=r>-1e299
    key=val-cI+h0+h1
    y=r[s]
    def cor(x): return np.corrcoef(x[s],y)[0,1]
    F=np.c_[val,cI,h0,h1,mr,mx,holes,lag][s]; Fn=['val','cost','Hin','Hout','minRank','maxPlaced','holes','lag']
    # 2-fold CV linear fit
    idx=np.arange(len(y));rng=np.random.default_rng(1);rng.shuffle(idx);a,b=idx[::2],idx[1::2]
    def cvfit(cols):
        X=np.c_[F[:,cols],np.ones(len(y))];pr=np.zeros(len(y))
        for tr,te in ((a,b),(b,a)):
            w=np.linalg.lstsq(X[tr],y[tr],rcond=None)[0];pr[te]=X[te]@w
        return np.corrcoef(pr,y)[0,1]
    X=np.c_[F[:,:4],np.ones(len(y))];w=np.linalg.lstsq(X,y,rcond=None)[0]
    print('%-22s W %5d samp %3d corr key %+.3f | val %+.3f cost %+.3f Hin %+.3f Hout %+.3f minR %+.3f holes %+.3f lag %+.3f | CV fit(val,cost,H) %+.3f all %+.3f | w val %.2f cost %.2f Hin %.2f Hout %.2f (key=1,-1,1,1)'%(
        fn.split('/')[-1],len(r),s.sum(),cor(key),cor(val),cor(-cI),cor(h0),cor(h1),cor(mr),cor(holes),cor(lag),cvfit([0,1,2,3]),cvfit(list(range(8))),w[0],w[1],w[2],w[3]))
