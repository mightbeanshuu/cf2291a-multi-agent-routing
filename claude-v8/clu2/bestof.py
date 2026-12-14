import sys,collections,statistics as st
# bestof.py TAG K BASE : best of K seeds of TAG (groups 1..K, K+1..2K) vs BASE seeds 1,2...
tag,K,base=sys.argv[1],int(sys.argv[2]),sys.argv[3]
d=collections.defaultdict(dict)
for l in open('res.txt'):
    p=l.split()
    if len(p)>=5 and p[4]: d[p[2]+'/'+p[3]][(p[0],int(p[1]))]=float(p[4])
allr=[];mr=[]
for t,v in sorted(d.items()):
    for g in range(4):
        b=v.get((base,g+1))
        sd=[v.get((tag,g*K+k+1)) for k in range(K)]
        if b is None or None in sd: continue
        allr.append(100*(max(sd)/b-1));mr.append(100*(st.mean(sd)/b-1))
print('%s best-of-%d vs %s: pairs %d mean %+.3f%% se %.3f | single mean %+.3f%%'%(tag,K,base,len(allr),st.mean(allr),st.stdev(allr)/len(allr)**.5,st.mean(mr)))
