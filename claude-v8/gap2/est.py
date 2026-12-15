# est.py: plausible points per test = official median x (converged % gain on its family copies)
import json,statistics as st,sys
L=[l.split() for l in open('../harvest/results.txt') if l.strip()]
per={i:[] for i in range(1,26)}
for l in L:
    for tok in l[3:]:
        a=tok.split(':')
        if len(a)>=2 and a[0].isdigit(): per[int(a[0])].append(float(a[1]))
bank={int(k):v[0] for k,v in json.load(open('../harvest/best.json')).items()}
pq={r['test']:r for r in json.load(open('../probes/pq/pq_pr_decoded.json'))}
# gains in %: (converged-mean, best-found) per test; filled from gap2 res + basin/b3 for dense
G=json.load(open(sys.argv[1] if len(sys.argv)>1 else 'gains.json'))
rows=[];tm=tb=tbank=0
for t in range(1,26):
    med=st.median(per[t]); bk=bank.get(t,max(per[t])); fam,gm,gb=G[str(t)]
    pm=med*gm/100; pb=med*gb/100
    over_bank=max(0,med*(1+gm/100)-bk)
    hb=pq[t]['hid_bound']; room=100*(hb/med-1)
    rows.append((pm,t,fam,med,bk,gm,gb,pm,pb,over_bank,pq[t]['share'],room))
    tm+=pm;tb+=pb;tbank+=over_bank
rows.sort(reverse=True)
print('| test | family | official median | bank | conv. gain % | best-found % | pts (conv) | pts (best) | pts over bank (conv) | hidden share of bound | bound room % |')
print('|---|---|---|---|---|---|---|---|---|---|---|')
for r in rows:
    _,t,fam,med,bk,gm,gb,pm,pb,ob,sh,room=r
    print('| #%d | %s | %.3f | %.3f | %+.2f | %+.2f | %.2f | %.2f | %.2f | %.3f | %.1f |'%(t,fam,med,bk,gm,gb,pm,pb,ob,sh,room))
print('| sum | | %.2f | %.2f | | | %.2f | %.2f | %.2f | | |'%(sum(st.median(per[t]) for t in per),sum(bank.get(t,max(per[t])) for t in per),tm,tb,tbank))
fs={}
for r in rows: fs.setdefault(r[2],[0,0,0]); fs[r[2]][0]+=r[7]; fs[r[2]][1]+=r[8]; fs[r[2]][2]+=r[9]
print(); print('| family | pts (conv) | pts (best) | over bank (conv) |'); print('|---|---|---|---|')
for f,v in sorted(fs.items(),key=lambda x:-x[1][0]): print('| %s | %.2f | %.2f | %.2f |'%(f,*v))
