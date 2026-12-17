import sys,numpy as np
# cor.py DUMP COMPFILE... : correlations of key / rollout with completion (log points, mean over files)
L=[l for l in open(sys.argv[1]).read().split('\n')[1:] if '|' in l]
st={int(l.split()[0]):(float(l.split()[1]),float(l.split()[2])) for l in L}
allk=np.array([v[0] for v in st.values()]);allr=np.array([v[1] for v in st.values()])
sc={}
for fn in sys.argv[2:]:
    for l in open(fn):
        a=l.split()
        if len(a)>=4 and a[2]=='points:' and float(a[3])>0: sc.setdefault(int(a[0]),[]).append(float(a[3]))
ids=sorted(sc);y=np.array([np.log(np.mean(sc[i])) for i in ids]);k=np.array([st[i][0] for i in ids]);r=np.array([st[i][1] for i in ids])
kr=np.array([(allk>st[i][0]).sum() for i in ids]);rr=np.array([(allr>st[i][1]).sum() for i in ids])
print('n %d  completion spread %.3f%%  best %.4f (keyrank %d rollrank %d)'%(len(ids),100*(y.max()-y.min()),np.exp(y.max()),kr[y.argmax()],rr[y.argmax()]))
print('corr(key,comp) %+.3f  corr(roll,comp) %+.3f  spearman key %+.3f roll %+.3f'%(np.corrcoef(k,y)[0,1],np.corrcoef(r,y)[0,1],np.corrcoef(np.argsort(np.argsort(k)),np.argsort(np.argsort(y)))[0,1],np.corrcoef(np.argsort(np.argsort(r)),np.argsort(np.argsort(y)))[0,1]))
for nm,grp in (('topkey20',[j for j in range(len(ids)) if kr[j]<20]),('toproll15',[j for j in range(len(ids)) if rr[j]<15]),('rest',[j for j in range(len(ids)) if kr[j]>=20 and rr[j]>=15])):
    if grp: print('%-10s n %2d mean comp %.4f max %.4f'%(nm,len(grp),np.exp(y[grp]).mean(),np.exp(y[grp]).max()))
