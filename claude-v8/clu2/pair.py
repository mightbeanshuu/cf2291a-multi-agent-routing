import sys,collections,statistics as st
A,Bn=sys.argv[1],sys.argv[2]
d=collections.defaultdict(dict)
for l in open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/clu2/res.txt'):
    p=l.split()
    if len(p)>=5 and p[4]: d[(p[2]+'/'+p[3],p[1])][p[0]]=float(p[4])
fam=collections.defaultdict(list)
for (t,s),v in sorted(d.items()):
    if A in v and Bn in v:
        f=t.split('/')[0]+':'+t.split('/')[1].split('_')[0] if '_' in t else t.split('/')[0]
        fam[f].append((t,s,100*(v[A]/v[Bn]-1)))
allr=[]
for f,l in fam.items():
    r=[x[2] for x in l];allr+=r
    print('%-14s pairs %2d mean %+.3f%% se %.3f wins %d/%d | %s'%(f,len(r),st.mean(r),(st.stdev(r)/len(r)**.5 if len(r)>1 else 0),sum(x>0 for x in r),len(r),' '.join('%+.2f'%x for x in r)))
if allr: print('ALL pairs %d mean %+.3f%%'%(len(allr),st.mean(allr)))
