import sys,collections,statistics as st
# pair.py RES binA binB : paired % (A vs B) per family prefix
fn,A,Bn=sys.argv[1],sys.argv[2],sys.argv[3]
d=collections.defaultdict(dict)
for l in open(fn):
    p=l.split()
    if len(p)>5: d[(p[4],p[2])][p[0]]=float(p[5])
fam=collections.defaultdict(list)
for (t,seed),v in sorted(d.items()):
    if A in v and Bn in v: fam[t.split('_')[0]].append((t,seed,v[A],v[Bn],100*(v[A]/v[Bn]-1)))
for f,l in fam.items():
    rs=[x[4] for x in l]
    print(f,'pairs %d  mean %s vs %s %+.3f%%  sd %.3f  se %.3f  wins %d/%d  sum %.3f vs %.3f'%(len(rs),A,Bn,st.mean(rs),st.stdev(rs),st.stdev(rs)/len(rs)**.5,sum(r>0 for r in rs),len(rs),sum(x[2] for x in l),sum(x[3] for x in l)))
    inst=collections.defaultdict(list)
    for x in l: inst[x[0]].append(x[4])
    print('   '+'  '.join('%s %+.2f'%(k.split('_')[1],st.mean(v)) for k,v in sorted(inst.items())))
