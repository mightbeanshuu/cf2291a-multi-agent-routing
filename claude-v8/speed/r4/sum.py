import sys,math,collections
fam={'dense':[1,2,11,14,15,24],'windowed':[3,4,9,16,17,22],'prec':[5,8,12,18,21,25],'clustered':[6,19],'sparse':[10,23],'lowsyn':[13],'small':[7,20]}
inv={('t%02d'%i):f for f,l in fam.items() for i in l}
rows=[l.split() for l in open(sys.argv[1]) if len(l.split())>=4]
D=collections.defaultdict(list);tot=[]
for r in rows:
    a,b=float(r[2]),float(r[3]);d=b-a;D[inv.get(r[0],'fresh')].append((d,100*d/a if a>0 else 0));tot.append(d)
for f,v in D.items():
    m=sum(x for x,_ in v)/len(v);mp=sum(y for _,y in v)/len(v);w=sum(1 for x,_ in v if x>0);l=sum(1 for x,_ in v if x<0)
    print('%-10s n=%2d mean diff %+.4f (%+.3f %%) wins %d losses %d'%(f,len(v),m,mp,w,l))
n=len(tot);m=sum(tot)/n;sd=(sum((x-m)**2 for x in tot)/(n-1))**.5 if n>1 else 0
print('ALL n=%d mean %+.4f se %.4f  -> per-25-test-set sum %+.3f (se %.3f)'%(n,m,sd/n**.5,25*m,25*sd/n**.5))
