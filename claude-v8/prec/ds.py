import sys; sys.path.insert(0,'.'); from inst import *
I=load(sys.argv[1]); n=I['n']; cap=int(sys.argv[2])
pm=[0]*n
for u,v in I['E']: pm[v]|=1<<u
lr=I['lr']
layer={0}; mx=0
for k in range(n):
    nl=set()
    must=0
    for x in range(n):
        if lr[x][1]<k+1: must|=1<<x   # must be placed among first k+1
    for s in layer:
        for x in range(n):
            if not (s>>x)&1 and (pm[x]&s)==pm[x] and lr[x][0]<=k and lr[x][1]>=k:
                t=s|(1<<x)
                if (t&must)==must: nl.add(t)
    layer=nl; mx=max(mx,len(layer))
    if k%20==0 or len(layer)>cap: print(k,len(layer),flush=True)
    if len(layer)>cap: print('exceeded at',k); break
print('max downsets per layer',mx)
