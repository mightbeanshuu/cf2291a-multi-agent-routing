import sys,math,numpy as np
def load(D,C,A):
    L=open(D).read().split('\n');invB=float(L[0].split()[1]);info={}
    for l in L[1:]:
        if '|' in l: a=l.split('|')[0].split(); info[int(a[0])]=(float(a[1]),float(a[2])*invB,float(a[3]))
    ap={int(l.split()[0]):float(l.split()[1]) for l in open(A)}
    X=[]
    for l in open(C):
        a=l.split()
        if len(a)<3: continue
        i=int(a[0]); v=info[i]; X.append((v[0],v[1],v[2],ap[i],math.log(float(a[2]))))
    return np.array(X)
QG=20011+39069
for dep in ('212','050'):
    for D in ('40','100'):
        x=load('../lbs/d%s.txt'%dep,'../lbs/comp%s.txt'%dep,'ap%s_%s.txt'%(dep,D))
        key=x[:,0]-x[:,1]+x[:,2]; ap=x[:,3]/QG
        k2=x[:,0]-x[:,1]+ap
        y=x[:,4]
        c=lambda a:np.corrcoef(a,y)[0,1]
        print('depth',dep,'D',D,'corr key %.3f | val-cost+AP %.3f | AP alone %.3f | H alone %.3f | val-cost %.3f'%(c(key),c(k2),c(ap),c(x[:,2]),c(x[:,0]-x[:,1])))
