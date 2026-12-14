import sys,collections,statistics as st
# pr.py res/TAG.txt... : paired % (a vs b) per family (prefix before _)
rows=[l.split() for fn in sys.argv[1:] for l in open(fn) if len(l.split())>=4]
fam=collections.defaultdict(list)
for r in rows:
    try: a,b=float(r[2]),float(r[3])
    except: continue
    fam[r[0].split('_')[0]].append((r[0],r[1],100*(a/b-1),r[4:6]))
allv=[]
for f,l in sorted(fam.items()):
    v=[x[2] for x in l];allv+=v
    se=st.stdev(v)/len(v)**.5 if len(v)>1 else 0
    tm=max(float(x[3][0]) for x in l if x[3]) if l[0][3] else 0
    print('%-4s n %2d mean %+.3f%% se %.3f wins %d/%d  maxCPU_a %.2f'%(f,len(v),st.mean(v),se,sum(x>0 for x in v),len(v),tm))
if len(fam)>1: print('ALL  n %2d mean %+.3f%% se %.3f'%(len(allv),st.mean(allv),st.stdev(allv)/len(allv)**.5))
