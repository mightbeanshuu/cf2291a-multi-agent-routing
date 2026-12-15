import collections,statistics as st,json
D=collections.defaultdict(list)
for l in open('res.txt'):
    a=l.split()
    try: D[(a[0],a[1],int(a[2]))].append(float(a[4]))
    except: pass
def inst(i):
    m1=st.mean(D[('base',i,1)]); ks=sorted(k for (t,j,k) in D if t=='base' and j==i)
    kk=[k for k in ks if k>=30] or [ks[-1]]; kl=max(kk,key=lambda k: st.mean(D[('base',i,k)])); ml=st.mean(D[('base',i,kl)]); best=max(v for (t,j,k),vv in D.items() if j==i for v in vv)
    return kl,100*(ml/m1-1),100*(best/m1-1)
T={10:['gs10a','e10','s10a'],23:['gs23a','e23','s23a'],6:['c6_1','c6_2'],19:['c19_1','c19_2'],13:['h13a','h13b'],
   9:['a09_2','a09_3'],22:['a22_2','a22_3'],7:['f07'],16:['f16'],20:['f20'],24:['f24']}
fam={10:'sparse',23:'sparse',6:'clustered',19:'clustered',13:'corr#13',9:'planted',22:'planted',7:'small',16:'small',20:'small',24:'small'}
G={}
for t,cs in T.items():
    r=[inst(c) for c in cs]
    for c,x in zip(cs,r): print(t,c,'conv k=%d conv %+.3f best %+.3f'%x)
    G[str(t)]=[fam[t],st.mean(x[1] for x in r),st.mean(x[2] for x in r)]
# dense: b3 8x 2-seed mean vs 1x (conv) and basin best-found vs clean 1.85 (best); others basin vs judge-emu / vs 1.85
dense={2:(.236,.495),5:(.270,.404),12:(.554,.709),18:(.444,.666),25:(.512,1.133),3:(.162,.373),15:(.258,.326),
       1:(.197,.263),4:(.213,.226),8:(.030,.040),11:(.019,.163),14:(.228,.466),21:(.03,.04),17:(.05,.07)}
for t,(a,b) in dense.items(): G[str(t)]=['dense',a,b]
json.dump(G,open('gains.json','w'),indent=0)
