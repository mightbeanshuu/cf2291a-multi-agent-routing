#!/usr/bin/env python3
import csv,collections,statistics as st
R=collections.defaultdict(list)
for row in csv.reader(open('res.csv')):
    if len(row)<5:continue
    tag,lab,inst,seed,pts=row[:5];pts=float(pts)
    if pts<0:continue
    R[(inst,lab)].append(pts)
fam={'lpd10/t01a':'dense','lpd10/t14a':'dense','lpd10/t15a':'dense','mirror9/t08':'lowrisk','mirror9/t21':'lowrisk','lpd10/t03a':'windowed','lpd10/t17a':'windowed','mirror9/t05':'windowed','mirror9/t18':'windowed','mirror9/t12':'prec10n','ms7e/t10_e1':'sparse','ms7e/t23_e1':'sparse','plant9/c09_rand':'chain','plant9/c22_rand':'chain','lpc8/c06a':'clustered','lpc8/c19a':'clustered','m13/t13s1':'corr','m13/t13s2':'corr'}
insts=list(fam)
print('%-16s %-9s %8s %8s %8s %8s %7s %7s'%('inst','family','champ','judgeEq','wide','best','hr%','hrJ%'))
F=collections.defaultdict(list)
for i in insts:
    ch=R[(i,'champ')]+R[(i,'champW11000')]+R[(i,'champW13000')]
    if not ch:continue
    cm=st.mean(ch);je=st.mean(R[(i,'champJ')]) if R[(i,'champJ')] else float('nan')
    offl=[x for k,v in R.items() if k[0]==i and k[1] not in('champ','champJ','champW11000','champW13000') for x in v]
    wd=max(offl) if offl else float('nan')
    best=max([wd]+ch) if offl else max(ch)
    hr=100*(best/cm-1);hj=100*(best/je-1)
    F[fam[i]].append((hr,hj))
    print('%-16s %-9s %8.3f %8.3f %8.3f %8.3f %7.2f %7.2f'%(i,fam[i],cm,je,wd,best,hr,hj))
print()
for f,v in F.items():print('%-10s headroom vs 4.7s %.2f%%  vs judge-eq %.2f%%'%(f,st.mean(x[0] for x in v),st.mean(x[1] for x in v)))
