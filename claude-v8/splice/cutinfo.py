import sys,random
inst=sys.argv[1];K=sys.argv[2:]
P=[list(map(int,open(f).read().split())) for f in K];n=len(P[0])
z={i:random.getrandbits(64) for i in range(1,n+1)}
H=[]
for p in P:
    h=0;hs=[]
    for x in p: h^=z[x];hs.append(h)
    H.append(hs)
useful=0;ident=0;pos=[]
for a in range(len(P)):
    for b in range(a+1,len(P)):
        last=-1
        for k in range(n-1):
            if H[a][k]==H[b][k]:
                # segment since previous cut differs?
                if P[a][last+1:k+1]!=P[b][last+1:k+1]: useful+=1;pos.append(k)
                else: ident+=1
                last=k
print(inst.split('/')[-1],"identical-segment cuts",ident,"differing-segment cuts",useful,"positions sample",sorted(pos)[::max(1,len(pos)//10)][:12])
