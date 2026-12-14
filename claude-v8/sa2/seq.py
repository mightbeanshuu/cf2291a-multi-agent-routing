import sys
f=open(sys.argv[1]).read().split();it=iter(f);n=int(next(it));next(it);next(it)
O=[];PI=[]
for i in range(n): next(it);O.append(int(next(it)));PI.append(int(next(it)));next(it)
p=[int(x)-1 for x in open(sys.argv[2]).read().split()]
so=sorted(range(n),key=lambda a:(O[a]/PI[a],a));rk=[0]*n
for i,a in enumerate(so):rk[a]=i
print(' '.join(str(rk[a]) for a in p[:120]))
