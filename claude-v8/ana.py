# ana.py: per-test official comparison. usage: python3 claude-v8/ana.py  (groups by name prefix before trailing b/c/d)
import re,statistics as st
rows={}
for l in open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/results/official-ab-dec11/pertest.txt'):
    if l.startswith('#') or not l.strip(): continue
    p=l.split(); d={}
    for x in p[2:]:
        try: k,v=x.split(':'); d[int(k)]=float(v)
        except: pass
    if len(d)==25:
        g=re.sub(r'(?<=\d)[b-e]$','',p[0]); rows.setdefault(g,[]).append(d)
base=rows['v14s4']+rows.get('v14s3',[])
bm={t:st.mean(x[t] for x in base) for t in range(1,26)}
print('base runs',len(base),'mean total',round(sum(bm.values()),3))
for g in sorted(rows):
    if not g.startswith(('v14a','v14i','v14g','v14b')): continue
    R=rows[g]; tot=[sum(x.values()) for x in R]
    d={t:st.mean(x[t] for x in R)-bm[t] for t in range(1,26)}
    top=sorted(d.items(),key=lambda kv:-abs(kv[1]))[:5]
    print(f"{g:8s} n={len(R)} mean {st.mean(tot):.3f} ({st.mean(tot)-sum(bm.values()):+.3f})  "+' '.join(f'#{t}:{v:+.2f}' for t,v in top))
