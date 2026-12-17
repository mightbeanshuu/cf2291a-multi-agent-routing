import sys,random,numpy as np
# sel.py DUMP NTOPKEY NTOPROLL NRAND : print selected state indices; stats to stderr
L=[l for l in open(sys.argv[1]).read().split('\n')[1:] if '|' in l]
st=[(int(l.split()[0]),float(l.split()[1]),float(l.split()[2])) for l in L]
k=np.array([s[1] for s in st]);r=np.array([s[2] for s in st]);ok=r>-1e299
print('states',len(st),'feasible rollouts',ok.sum(),'corr(key,roll) %.3f'%np.corrcoef(k[ok],r[ok])[0,1],file=sys.stderr)
a,b,c=map(int,sys.argv[2:5]);random.seed(1)
bk=sorted(range(len(st)),key=lambda i:-k[i]);br=sorted(range(len(st)),key=lambda i:-r[i])
S=[];[S.append(i) for i in bk[:a]+br[:b] if i not in S]
rest=[i for i in range(len(st)) if i not in S];S+=random.sample(rest,min(c,len(rest)))
print(' '.join(str(st[i][0]) for i in S))
