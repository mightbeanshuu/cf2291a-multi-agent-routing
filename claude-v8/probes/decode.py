#!/usr/bin/env python3
"""Decode probes/raw.txt into probes/decoded.csv. Memory channels are exact (MB = 22 + level), time channels rough."""
import csv,os
D=os.path.dirname(os.path.abspath(__file__))
dec={
 # name: (memory -> value, time -> value, memory label, time label)
 'PC':(lambda mb:50+.25*(mb-22), lambda ms:40+1.5*round((ms-625)/100),'full_assign_mean','band48_mean_rough'),
 'PD':(lambda mb:.5*(mb-22),      lambda ms:.02*round((ms-625)/200),'assign_meanS','assign_meanR_rough'),
 'PE':(lambda mb:.002*(mb-22),    lambda ms:.05*round((ms-625)/200),'assign_meanR','frac_S_ge50_rough'),
 'PF':(lambda mb:.001*(mb-22),    lambda ms:.05*round((ms-625)/150),'frac_S_ge90','meanR_all_rough'),
 'PG':(lambda mb:.5*(mb-22),      lambda ms:.05*round((ms-625)/150)-.5,'max_S','corr_SR_rough'),
 'PH':(lambda mb:.002*(mb-22),    lambda ms:.01*round((ms-625)/150),'minR_among_S80_avg','frac_R_lt05_rough'),
 'PK':(lambda mb:(mb-22)/2,        lambda ms:(ms>900)*1.0,'S80_chains(cap100)','path_not_valid'),
 'PI':(lambda mb:.005*(mb-22),    lambda ms:.02*round((ms-625)/150),'meanR_S80','frac_S_ge80_rough'),
}
rows={}
for line in open(D+'/raw.txt'):
    if line.startswith('#') or not line.strip():continue
    f=line.split();sid,name=f[0],f[1]
    for x in f[2:]:
        t,p,ms,mb=x.split(':');t=int(t);r=rows.setdefault(t,{'test':t})
        if name in dec:
            m,ti,lm,lt=dec[name];r[lm]=round(m(int(mb)),4);r[lt]=round(ti(int(ms)),4)
        if name=='PA':r['PA_mem_k']=round((int(mb)-2)/10)
cols=['test','full_assign_mean','band48_mean_rough','assign_meanS','assign_meanR','assign_meanR_rough','frac_S_ge50_rough','frac_S_ge90','meanR_all_rough','max_S','corr_SR_rough','minR_among_S80_avg','frac_R_lt05_rough','meanR_S80','frac_S_ge80_rough','S80_chains(cap100)','path_not_valid','PA_mem_k']
extra=sorted({k for r in rows.values() for k in r}-set(cols))
with open(D+'/decoded.csv','w',newline='') as fo:
    w=csv.DictWriter(fo,fieldnames=cols+extra);w.writeheader()
    for t in sorted(rows):w.writerow(rows[t])
print(open(D+'/decoded.csv').read())
