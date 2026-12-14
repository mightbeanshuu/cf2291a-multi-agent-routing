#!/usr/bin/env python3
# pair.py TAG LABA LABB : paired % diff of B over A (same inst, seed)
import csv,sys,statistics as st,math,re
tag,a,b=sys.argv[1:4]
D={};W={}
for row in csv.reader(open('res.csv')):
    if len(row)<5 or row[0]!=tag:continue
    D[(row[1],row[2],row[3])]=float(row[4])
    m=re.search(r'wavg=(\d+)',row[6] if len(row)>6 else '')
    if m:W.setdefault((row[1],row[2]),[]).append(int(m.group(1)))
ds=[];per={}
for (l,i,s),v in D.items():
    if l==a and (b,i,s) in D and v>0 and D[(b,i,s)]>0:
        d=100*(D[(b,i,s)]/v-1);ds.append(d);per.setdefault(i,[]).append(d)
for i,v in sorted(per.items()):
    wa=W.get((a,i),[0]);wb=W.get((b,i),[0])
    print('  %-16s %+.3f%% (n=%d)  wavg %s -> %s'%(i,st.mean(v),len(v),int(st.mean(wa)),int(st.mean(wb))))
if len(ds)>1:print('%s vs %s: %+.3f%% se %.3f wins %d/%d'%(b,a,st.mean(ds),st.stdev(ds)/math.sqrt(len(ds)),sum(x>0 for x in ds),len(ds)))
