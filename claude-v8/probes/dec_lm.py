# dec_lm.py: decode probes PL/PM from raw.txt lines "<id> <name> 1:pts:ms:MB ..." and compare with copies (loc_lm.txt)
import sys,re
rows={}
for l in open('raw.txt'):
    a=l.split()
    if len(a)<3 or a[1] not in('PL','PM'):continue
    for t in a[2:]:
        p=t.split(':')
        if len(p)<4:continue
        k=int(p[0]);ms=int(p[2]);mb=int(p[3]);ct=round((ms-600)/150)
        d=rows.setdefault(k,{})
        if a[1]=='PL': d['dfCB']=.40+.004*(mb-20); d['R/l~']=.30+.02*ct
        else: d['Q/n']=.5*(mb-20); d['G/l~']=30+2*ct
loc={}
for l in open('loc_lm.txt'):
    a=l.split(); loc.setdefault(int(a[0]),[]).append(a[1:])
for k in sorted(rows):
    print(k, ' '.join(f'{x} {v:.3f}' for x,v in rows[k].items()), '| copies:', ' ; '.join(' '.join(c) for c in loc.get(k,[])))
