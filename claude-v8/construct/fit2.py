# implied key weights from the L-pair fit (all data): new key = K + sum (offsc*w_f/sc_f) f
import sys; sys.argv=['fit.py']+sys.argv[1:]
exec(open('fit.py').read().split("for kind in ('L', 'S'):")[0])
for feats in (['V','C','Hin','Hout'],['V','C','Hin','Hout','ag']):
    tr=[pairs(data[i],'L') for i in data]; X=np.vstack([t[0] for t in tr]); off=np.concatenate([t[1] for t in tr])
    w,idx=fit(X,off,feats)
    base={'V':1,'C':-1,'Hin':1,'Hout':1,'ag':-1}
    print(feats, ' '.join('%s: %+.3f (base %+d -> %+.3f, x%.2f)'%(f,offsc*wi/sc[j],base[f],base[f]+offsc*wi/sc[j],(base[f]+offsc*wi/sc[j])/base[f]) for f,wi,j in zip(feats,w,idx)))
