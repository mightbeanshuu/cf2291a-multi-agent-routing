import sys,collections,statistics as st
# sum.py TAG [TAG...] : % vs v14a1 (mean of available v14a1 seeds) per instance
base=collections.defaultdict(list)
for l in open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/ls/base.txt'):
    p=l.split(); base[(p[2],p[3])].append(float(p[4]))
res=collections.defaultdict(lambda: collections.defaultdict(list))
for l in open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/ls/res.txt'):
    p=l.split()
    if len(p)>=5 and p[4]: res[p[0]][(p[2],p[3])].append(float(p[4]))
for tag in sys.argv[1:]:
    out=[];tot=[]
    for k,v in sorted(res[tag].items()):
        if k in base:
            d=100*(st.mean(v)/st.mean(base[k])-1);tot.append(d);out.append('%s %+.2f'%(k[1],d))
    print('%-12s mean %+.3f%%  n=%d | %s'%(tag,st.mean(tot) if tot else 0,len(tot),'  '.join(out)))
