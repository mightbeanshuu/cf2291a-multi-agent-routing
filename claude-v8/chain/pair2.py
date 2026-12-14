#!/usr/bin/env python3
# pair2.py LABA LABB [instfilter] : paired % diff of B over A by (inst,seed) across all tags in res.csv (last row wins)
import csv,sys,statistics as st,math
a,b=sys.argv[1:3]; flt=sys.argv[3] if len(sys.argv)>3 else ''
D={}
for row in csv.reader(open('res.csv')):
    if len(row)<5: continue
    D[(row[1],row[2],row[3])]=float(row[4])
ds=[];per={}
for (l,i,s),v in sorted(D.items()):
    if l==a and flt in i and (b,i,s) in D and v>0:
        vb=D[(b,i,s)]; d=100*(vb/v-1) if vb>0 else -100.0
        ds.append(d);per.setdefault(i,[]).append((d,v,vb))
for i,v in sorted(per.items()):
    print('  %-18s %+.3f%%  (n=%d)  %s'%(i,st.mean(x[0] for x in v),len(v),' '.join('%.3f/%.3f'%(x[1],x[2]) for x in v)))
if len(ds)>1:print('%s vs %s: %+.3f%% se %.3f wins %d/%d'%(b,a,st.mean(ds),st.stdev(ds)/math.sqrt(len(ds)),sum(x>0 for x in ds),len(ds)))
